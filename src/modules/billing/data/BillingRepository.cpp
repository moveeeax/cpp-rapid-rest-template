#include "modules/billing/data/BillingRepository.hpp"

#include <stdexcept>
#include <string_view>

#include "platform/db/Database.hpp"
#include "platform/db/SqlErrors.hpp"

namespace Repositories {

std::vector<Domain::Package> PackageRepository::list_active() {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec(std::string("SELECT ") + kColumns + " FROM billing_packages WHERE active = TRUE ORDER BY " +
                          kOrderBy);
        std::vector<Domain::Package> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(Domain::Package::from_row(row));
        return out;
    });
}

Domain::Package PackageRepository::create(
    const std::string& title, std::int64_t amount_cents, std::int64_t credits, bool active, int sort) {
    return Database::get().execute_write([&](auto& txn) {
        auto r =
            txn.exec_params(std::string("INSERT INTO billing_packages (title, amount_cents, credits, active, sort) "
                                        "VALUES ($1, $2, $3, $4, $5) RETURNING ") +
                                kColumns,
                            title,
                            amount_cents,
                            credits,
                            active,
                            sort);
        return Domain::Package::from_row(r[0]);
    });
}

Domain::Package PackageRepository::update(const std::string& id,
                                          std::optional<std::string> title,
                                          std::optional<std::int64_t> amount_cents,
                                          std::optional<std::int64_t> credits,
                                          std::optional<bool> active,
                                          std::optional<int> sort) {
    return Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params(std::string("UPDATE billing_packages SET "
                                             "title = COALESCE($1, title), "
                                             "amount_cents = COALESCE($2, amount_cents), "
                                             "credits = COALESCE($3, credits), "
                                             "active = COALESCE($4, active), "
                                             "sort = COALESCE($5, sort) "
                                             "WHERE id = $6 RETURNING ") +
                                     kColumns,
                                 title,
                                 amount_cents,
                                 credits,
                                 active,
                                 sort,
                                 id);
        if (r.empty())
            throw PackageNotFound{};
        return Domain::Package::from_row(r[0]);
    });
}

void PackageRepository::remove(const std::string& id) {
    Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params("DELETE FROM billing_packages WHERE id = $1 RETURNING id", id);
        if (r.empty())
            throw PackageNotFound{};
        return 0;
    });
}

Domain::Payment PaymentRepository::create(const std::string& user_id,
                                          const std::string& provider_order_id,
                                          std::int64_t amount_cents,
                                          const std::string& currency,
                                          std::int64_t credits_expected,
                                          std::int64_t rate_snapshot,
                                          std::optional<std::string> package_id) {
    return detail::translate_sql(
        [&] {
            return Database::get().execute_write([&](auto& txn) {
                auto r = txn.exec_params(
                    std::string("INSERT INTO payments (user_id, provider, provider_order_id, amount_cents, "
                                "currency, credits_expected, rate_snapshot, package_id, status) "
                                "VALUES ($1, 'paypal', $2, $3, $4, $5, $6, $7, 'created') RETURNING ") +
                        kColumns,
                    user_id,
                    provider_order_id,
                    amount_cents,
                    currency,
                    credits_expected,
                    rate_snapshot,
                    package_id);
                return Domain::Payment::from_row(r[0]);
            });
        },
        [](std::string_view ss) {
            if (ss == "23505")
                throw DuplicatePaymentOrder{};
        });
}

std::optional<Domain::Payment> PaymentRepository::find_by_order_id(const std::string& provider_order_id,
                                                                   bool from_primary) {
    auto query = [&](auto& txn) -> std::optional<Domain::Payment> {
        auto r = txn.exec_params(std::string("SELECT ") + kColumns + " FROM payments WHERE provider_order_id = $1",
                                 provider_order_id);
        if (r.empty())
            return std::nullopt;
        return Domain::Payment::from_row(r[0]);
    };
    return from_primary ? Database::get().execute_read_primary(query) : Database::get().execute_read(query);
}

std::optional<Domain::Payment> PaymentRepository::find_by_capture_id(const std::string& provider_capture_id) {
    return Database::get().execute_read([&](auto& txn) -> std::optional<Domain::Payment> {
        auto r = txn.exec_params(std::string("SELECT ") + kColumns + " FROM payments WHERE provider_capture_id = $1",
                                 provider_capture_id);
        if (r.empty())
            return std::nullopt;
        return Domain::Payment::from_row(r[0]);
    });
}

bool PaymentRepository::mark_approved(const std::string& provider_order_id) {
    return Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params(
            "UPDATE payments SET status = 'approved' WHERE provider_order_id = $1 AND status = 'created' "
            "RETURNING id",
            provider_order_id);
        if (!r.empty())
            return true;
        auto pr = txn.exec_params("SELECT id FROM payments WHERE provider_order_id = $1", provider_order_id);
        if (pr.empty())
            throw PaymentNotFound{};
        return false;
    });
}

std::vector<Domain::Payment> PaymentRepository::list_by_status(const std::string& status, int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(std::string("SELECT ") + kColumns +
                                     " FROM payments WHERE status = $1 ORDER BY created_at DESC LIMIT $2 OFFSET $3",
                                 status,
                                 limit,
                                 offset);
        std::vector<Domain::Payment> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(Domain::Payment::from_row(row));
        return out;
    });
}

PaymentRepository::Page PaymentRepository::list_filtered(const Filters& f, int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        const std::string where =
            " WHERE ($1::text IS NULL OR status = $1)"
            "   AND ($2::uuid IS NULL OR user_id = $2::uuid)";

        auto rows = txn.exec_params(std::string("SELECT ") + kColumns + " FROM payments" + where +
                                        " ORDER BY created_at DESC LIMIT $3 OFFSET $4",
                                    f.status,
                                    f.user_id,
                                    limit,
                                    offset);
        Page p;
        p.entries.reserve(rows.size());
        for (const auto& row : rows)
            p.entries.push_back(Domain::Payment::from_row(row));

        auto cnt = txn.exec_params(std::string("SELECT COUNT(*) FROM payments") + where, f.status, f.user_id);
        p.total = cnt.at(0).at(0).template as<long>();
        return p;
    });
}

Domain::BillingSettings BillingSettingsRepository::get(bool from_primary) {
    auto query = [&](auto& txn) {
        auto r = txn.exec(
            "SELECT credits_per_unit, min_amount_cents, max_amount_cents, updated_at FROM billing_settings "
            "WHERE id = 1");
        if (r.empty())
            throw std::runtime_error("billing_settings row missing — migration 008 did not seed it");
        return Domain::BillingSettings::from_row(r[0]);
    };
    return from_primary ? Database::get().execute_read_primary(query) : Database::get().execute_read(query);
}

Domain::BillingSettings BillingSettingsRepository::update(std::int64_t credits_per_unit,
                                                          std::int64_t min_amount_cents,
                                                          std::int64_t max_amount_cents) {
    return Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params(
            "UPDATE billing_settings SET credits_per_unit = $1, min_amount_cents = $2, max_amount_cents = $3 "
            "WHERE id = 1 RETURNING credits_per_unit, min_amount_cents, max_amount_cents, updated_at",
            credits_per_unit,
            min_amount_cents,
            max_amount_cents);
        if (r.empty())
            throw std::runtime_error("billing_settings row missing — migration 008 did not seed it");
        return Domain::BillingSettings::from_row(r[0]);
    });
}

}  // namespace Repositories
