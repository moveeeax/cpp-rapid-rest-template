/**
 * @file BillingMetricsRepository.hpp
 * @brief Aggregate queries backing the admin billing-metrics endpoint. One
 *        parameterized query per aggregate block, run inside a single read
 *        transaction so the whole response is a consistent snapshot.
 *
 * Window semantics (see the admin controller's period -> MetricsWindow
 * mapping):
 *   - revenue/count/avg, conversion, and refunds are all windowed as
 *     `created_at >= now() - interval '<N>'` — a ROLLING window, not
 *     calendar-aligned.
 *   - the `series` block is calendar/bucket-aligned instead (it has to be,
 *     to produce fixed-width buckets with no gaps): its span is
 *     `[date_trunc(bucket, now()) - (bucket_count-1)*step, date_trunc(bucket, now())]`,
 *     which is very close to but not bit-identical to the rolling window
 *     above (it can extend up to one bucket-width earlier). Both are correct
 *     readings of "the last day/week/month"; they just don't sum to bit-for-
 *     bit the same total, same as any dashboard mixing a rolling KPI with a
 *     calendar-bucketed chart.
 *   - `outstanding_credits` / `outstanding_value_cents` are NOT windowed at
 *     all — `wallet_balances` is a point-in-time liability snapshot, not an
 *     event stream, so "outstanding as of now" is the only meaningful
 *     reading.
 *
 * "Ever captured money" vs "captured only": revenue/count/avg,
 * conversion_captured, the series bucketing, and top_packages/top_users all
 * filter on `status IN ('captured', 'refunded')`, NOT `status = 'captured'`
 * alone. `Wallet::refund_capture` flips a payment's status from `captured`
 * to `refunded` once the CUMULATIVE refunded total reaches the full
 * `amount_cents` (see migrations/007_billing.sql's status comment and
 * Wallet.hpp's refund_capture doc, step 5) — a PARTIAL refund leaves
 * `status = 'captured'` untouched. Filtering on `status = 'captured'` alone
 * would therefore drop a fully-refunded (or fully charged-back — a
 * capture-reversed webhook event drives the identical debit path) payment
 * out of gross revenue/conversion/top-lists entirely, while `refunds_cents`
 * still counts its refund as a deduction — double-penalizing it (removed
 * from gross AND shown as a refund) and inconsistent with a partial refund,
 * which stays fully in gross. `status IN ('captured', 'refunded')` means
 * "this payment's money was successfully captured at checkout, whatever
 * happened afterward" — the correct base for gross revenue and for
 * `conversion` (which an admin reads as "did checkout succeed", not "is it
 * still unrefunded right now"). `refunds_cents`/`refunds_count` remain the
 * single, separate deduction line — gross revenue minus refunds is the
 * intended way to read net, exactly as it would be for a partial refund.
 *
 * Money math: `outstanding_value_cents = outstanding_credits * 100 /
 * credits_per_unit` (integer division) — the exact inverse of how the
 * top-up flow computes `credits_expected = amount_cents * credits_per_unit
 * / 100` for a custom top-up (migration 008's column comment:
 * credits_per_unit is "credits granted per 100 cents"). The caller passes
 * the CURRENT rate (Repositories::BillingSettingsRepository::get()
 * .credits_per_unit) in — this repository does not read billing_settings
 * itself, so there is exactly one place (the admin controller) that decides
 * which rate is "current".
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Repositories {

/**
 * @brief `period` (day/week/month, validated by the controller) resolved
 *        into the SQL knobs the repository needs: the rolling window for
 *        the scalar aggregates, and the bucket shape for `series`.
 */
struct MetricsWindow {
    std::string period;            // "day" | "week" | "month" — echoed back in the response
    std::string rolling_interval;  // "24 hours" | "7 days" | "30 days" — the scalar-aggregate window
    std::string bucket_field;      // "hour" | "day" — date_trunc() field for `series`
    std::string bucket_step;       // "1 hour" | "1 day" — generate_series() step
    std::string bucket_span;       // (bucket_count - 1) * bucket_step, precomputed as its own interval
                                   // literal so the SQL never has to multiply an interval by an
                                   // integer parameter (Postgres's operator resolution for that combination
                                   // is not guaranteed to be unambiguous across versions — a literal offset
                                   // sidesteps the question entirely).
    int bucket_count;              // 24 | 7 | 30 — exact row count `series` will have

    static MetricsWindow for_period(const std::string& period);
};

struct MetricsSeriesPoint {
    std::string bucket_start;  // ISO-8601, UTC
    std::int64_t revenue_cents{0};
    std::int64_t payments_count{0};
};

struct MetricsTopPackage {
    std::string package_id;
    std::string title;
    std::int64_t revenue_cents{0};
    std::int64_t payments_count{0};
};

struct MetricsTopUser {
    std::string user_id;
    std::string email;
    std::int64_t topup_credits{0};
    std::int64_t revenue_cents{0};
};

struct BillingMetrics {
    std::int64_t revenue_cents{0};
    std::int64_t payments_count{0};
    std::int64_t avg_payment_cents{0};

    std::int64_t conversion_created{0};
    std::int64_t conversion_captured{0};
    double conversion_rate{0.0};

    std::int64_t refunds_cents{0};
    std::int64_t refunds_count{0};

    std::int64_t outstanding_credits{0};
    std::int64_t outstanding_value_cents{0};

    std::vector<MetricsSeriesPoint> series;
    std::vector<MetricsTopPackage> top_packages;
    std::vector<MetricsTopUser> top_users;
};

class BillingMetricsRepository {
public:
    /**
     * @brief Run every aggregate block in one read transaction.
     * @param w calendar/window shape for @p w.period (MetricsWindow::for_period).
     * @param credits_per_unit the CURRENT rate (credits per 100 cents) from
     *        `billing_settings`, supplied by the caller — see file doc comment.
     */
    BillingMetrics get(const MetricsWindow& w, std::int64_t credits_per_unit);
};

}  // namespace Repositories
