#include "modules/billing/data/BillingMetricsRepository.hpp"

#include <limits>
#include <pqxx/pqxx>
#include <utility>

#include "modules/billing/domain/Money.hpp"
#include "platform/db/Database.hpp"
#include "platform/utils/Time.hpp"

namespace Repositories {

MetricsWindow MetricsWindow::for_period(const std::string& period) {
    if (period == "day")
        return {"day", "24 hours", "hour", "1 hour", "23 hours", 24};
    if (period == "month")
        return {"month", "30 days", "day", "1 day", "29 days", 30};
    // "week" is the default the controller falls back to — also the
    // fallback here so an internal misuse degrades to something sane
    // instead of an unrelated period silently reusing "day"'s shape.
    return {"week", "7 days", "day", "1 day", "6 days", 7};
}

BillingMetrics BillingMetricsRepository::get(const MetricsWindow& w, std::int64_t credits_per_unit) {
    return Database::get().execute_read([&](auto& txn) -> BillingMetrics {
        BillingMetrics m;

        // ── revenue / count / avg (ever-captured, rolling window) ──────────
        // status IN ('captured','refunded') — see file doc comment on why a
        // fully-refunded payment must stay in gross revenue.
        auto rev = txn.exec_params(
            "SELECT COALESCE(SUM(amount_cents), 0) AS revenue, COUNT(*) AS cnt "
            "FROM payments "
            "WHERE status IN ('captured', 'refunded') AND created_at >= now() - $1::interval",
            w.rolling_interval);
        m.revenue_cents = rev[0]["revenue"].template as<std::int64_t>();
        m.payments_count = rev[0]["cnt"].template as<std::int64_t>();
        m.avg_payment_cents = m.payments_count > 0 ? m.revenue_cents / m.payments_count : 0;

        // ── conversion: ever-captured vs every payment created in-window ───
        auto conv = txn.exec_params(
            "SELECT COUNT(*) AS total, "
            "       COUNT(*) FILTER (WHERE status IN ('captured', 'refunded')) AS captured "
            "FROM payments "
            "WHERE created_at >= now() - $1::interval",
            w.rolling_interval);
        m.conversion_created = conv[0]["total"].template as<std::int64_t>();
        m.conversion_captured = conv[0]["captured"].template as<std::int64_t>();
        m.conversion_rate = m.conversion_created > 0
                                ? static_cast<double>(m.conversion_captured) / static_cast<double>(m.conversion_created)
                                : 0.0;

        // ── refunds: only rows that actually debited the wallet ────────────
        // (outcome='applied' — 'skipped_insufficient'/'skipped_zero_credits'
        // rows are durable attempt markers, not money that actually moved;
        // see migrations/007_billing.sql and Wallet::refund_capture).
        auto refunds = txn.exec_params(
            "SELECT COALESCE(SUM(amount_cents), 0) AS total, COUNT(*) AS cnt "
            "FROM billing_refunds "
            "WHERE outcome = 'applied' AND created_at >= now() - $1::interval",
            w.rolling_interval);
        m.refunds_cents = refunds[0]["total"].template as<std::int64_t>();
        m.refunds_count = refunds[0]["cnt"].template as<std::int64_t>();

        // ── outstanding liability: all-time, not windowed ──────────────────
        auto outstanding = txn.exec("SELECT COALESCE(SUM(credits), 0) AS total FROM wallet_balances");
        m.outstanding_credits = outstanding[0]["total"].template as<std::int64_t>();
        // Integer math, exact inverse of credits = amount_cents * credits_per_unit / 100
        // (the top-up flow) — see file doc comment.
        // credits_per_unit > 0 is a DB CHECK constraint (migration 008), but
        // guard anyway rather than trust that invariant across a boundary.
        m.outstanding_value_cents = credits_per_unit > 0
                                        ? Billing::mul_div(m.outstanding_credits, 100, credits_per_unit)
                                              .value_or(std::numeric_limits<std::int64_t>::max())
                                        : 0;

        // ── series: calendar-bucketed, LEFT JOINed so empty buckets are 0 ──
        auto series_rows = txn.exec_params(
            "SELECT gs.bucket_start AS bucket_start, "
            "       COALESCE(SUM(p.amount_cents), 0) AS revenue, "
            "       COUNT(p.id) AS cnt "
            "FROM generate_series("
            "       date_trunc($1::text, now()) - $2::interval, "
            "       date_trunc($1::text, now()), "
            "       $3::interval"
            "     ) AS gs(bucket_start) "
            "LEFT JOIN payments p "
            "       ON date_trunc($1::text, p.created_at) = gs.bucket_start "
            "      AND p.status IN ('captured', 'refunded') "
            "GROUP BY gs.bucket_start "
            "ORDER BY gs.bucket_start",
            w.bucket_field,
            w.bucket_span,
            w.bucket_step);
        m.series.reserve(series_rows.size());
        for (const auto& row : series_rows) {
            MetricsSeriesPoint pt;
            pt.bucket_start = Utils::Time::pg_to_iso8601(row["bucket_start"].template as<std::string>());
            pt.revenue_cents = row["revenue"].template as<std::int64_t>();
            pt.payments_count = row["cnt"].template as<std::int64_t>();
            m.series.push_back(std::move(pt));
        }

        // ── top packages: ever-captured payments in-window, by revenue ─────
        auto pkg_rows = txn.exec_params(
            "SELECT bp.id AS package_id, bp.title AS title, "
            "       SUM(p.amount_cents) AS revenue, COUNT(*) AS cnt "
            "FROM payments p "
            "JOIN billing_packages bp ON bp.id = p.package_id "
            "WHERE p.status IN ('captured', 'refunded') AND p.created_at >= now() - $1::interval "
            "GROUP BY bp.id, bp.title "
            "ORDER BY revenue DESC "
            "LIMIT 5",
            w.rolling_interval);
        m.top_packages.reserve(pkg_rows.size());
        for (const auto& row : pkg_rows) {
            MetricsTopPackage tp;
            tp.package_id = row["package_id"].template as<std::string>();
            tp.title = row["title"].template as<std::string>();
            tp.revenue_cents = row["revenue"].template as<std::int64_t>();
            tp.payments_count = row["cnt"].template as<std::int64_t>();
            m.top_packages.push_back(std::move(tp));
        }

        // ── top users: ever-captured payments in-window, by top-up credits ─
        auto user_rows = txn.exec_params(
            "SELECT p.user_id AS user_id, u.email AS email, "
            "       SUM(p.credits_expected) AS credits, SUM(p.amount_cents) AS revenue "
            "FROM payments p "
            "JOIN users u ON u.id = p.user_id "
            "WHERE p.status IN ('captured', 'refunded') AND p.created_at >= now() - $1::interval "
            "GROUP BY p.user_id, u.email "
            "ORDER BY credits DESC "
            "LIMIT 5",
            w.rolling_interval);
        m.top_users.reserve(user_rows.size());
        for (const auto& row : user_rows) {
            MetricsTopUser tu;
            tu.user_id = row["user_id"].template as<std::string>();
            tu.email = row["email"].template as<std::string>();
            tu.topup_credits = row["credits"].template as<std::int64_t>();
            tu.revenue_cents = row["revenue"].template as<std::int64_t>();
            m.top_users.push_back(std::move(tu));
        }

        return m;
    });
}

}  // namespace Repositories
