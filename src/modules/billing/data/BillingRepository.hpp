/**
 * @file BillingRepository.hpp
 * @brief All SQL touching `billing_packages`, `payments` and
 *        `billing_settings` lives here.
 *
 * `wallet_entries` / `wallet_balances` are deliberately NOT exposed by a
 * repository in this file: src/modules/billing/data/Wallet.hpp is the only code allowed
 * to write the ledger (one atomic transaction spanning both tables plus the
 * `payments` row it credits/refunds against), and it talks to those two
 * tables directly. Keeping that write path out of a general-purpose
 * repository is what makes "wallet_entries is insert-only, no update/delete
 * method exists anywhere" true by construction rather than by convention.
 */

#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "modules/billing/domain/Billing.hpp"
#include "platform/db/CrudBase.hpp"
#include "platform/db/RepoErrors.hpp"

namespace Repositories {

// Stable 409/404 codes carried on the exception — see RoleRepository::RoleInUse
// for the pattern this mirrors.
struct PackageNotFound : NotFoundError {
    PackageNotFound() : NotFoundError("billing_package") {}
};

struct PaymentNotFound : NotFoundError {
    PaymentNotFound() : NotFoundError("payment") {}
};

struct DuplicatePaymentOrder : ConflictError {
    DuplicatePaymentOrder() : ConflictError("order_exists", "A payment for that provider order already exists") {}
};

/**
 * @brief `billing_packages` — the admin-managed sale catalogue.
 */
class PackageRepository : public CrudBase<PackageRepository, Domain::Package, std::string> {
public:
    // CrudBase contract — supplies find(id) / list(limit,offset) / count().
    static constexpr const char* kTable = "billing_packages";
    static constexpr const char* kColumns = "id, title, amount_cents, credits, active, sort, created_at, updated_at";
    static constexpr const char* kIdColumn = "id";
    static constexpr const char* kOrderBy = "sort ASC, created_at ASC";

    /// Packages shown to end users on the top-up screen.
    std::vector<Domain::Package> list_active();

    Domain::Package create(
        const std::string& title, std::int64_t amount_cents, std::int64_t credits, bool active, int sort);

    /// Partial update: pass nullopt for any field that should keep its current value.
    Domain::Package update(const std::string& id,
                           std::optional<std::string> title,
                           std::optional<std::int64_t> amount_cents,
                           std::optional<std::int64_t> credits,
                           std::optional<bool> active,
                           std::optional<int> sort);

    void remove(const std::string& id);
};

/**
 * @brief `payments` — one row per provider order. Rows are never deleted
 *        (payments.user_id is ON DELETE RESTRICT — see UserRepository::remove)
 *        so there is deliberately no remove() here.
 */
class PaymentRepository : public CrudBase<PaymentRepository, Domain::Payment, std::string> {
public:
    // CrudBase contract. kOwnerColumn enables find_owned/list_owned/count_owned
    // for the user-facing "my payments" reads without an IDOR.
    static constexpr const char* kTable = "payments";
    static constexpr const char* kColumns =
        "id, user_id, provider, provider_order_id, provider_capture_id, amount_cents, currency, "
        "credits_expected, rate_snapshot, package_id, status, failure_reason, created_at, updated_at";
    static constexpr const char* kIdColumn = "id";
    static constexpr const char* kOwnerColumn = "user_id";
    static constexpr const char* kOrderBy = "created_at DESC";

    /**
     * @brief Create a `created` payment row for a fresh provider order.
     *        Throws DuplicatePaymentOrder on UNIQUE(provider_order_id).
     */
    Domain::Payment create(const std::string& user_id,
                           const std::string& provider_order_id,
                           std::int64_t amount_cents,
                           const std::string& currency,
                           std::int64_t credits_expected,
                           std::int64_t rate_snapshot,
                           std::optional<std::string> package_id);

    /// @p from_primary — see CrudBase::find. A capture attempted moments
    /// after top-up created this row must not spuriously 404 because of
    /// replica lag; the capture flow always passes true.
    std::optional<Domain::Payment> find_by_order_id(const std::string& provider_order_id, bool from_primary = false);

    std::optional<Domain::Payment> find_by_capture_id(const std::string& provider_capture_id);

    /**
     * @brief Provider order approved (buyer authorised, not yet captured).
     *        Only fires from `created` so an out-of-order webhook can't
     *        regress an already-captured/refunded payment back to `approved`.
     *
     * @return true if the transition applied; false if the order is known
     *         but no longer in `created` (already approved/captured/failed/
     *         refunded) — a duplicate or out-of-order APPROVED webhook is a
     *         no-op, not an error, so the provider doesn't redeliver it
     *         forever.
     * @throws PaymentNotFound only when @p provider_order_id is genuinely
     *         unknown.
     */
    bool mark_approved(const std::string& provider_order_id);

    std::vector<Domain::Payment> list_by_status(const std::string& status, int limit, int offset);

    // ── Admin listing ─────────────────────────────────────────────────────
    // Mirrors AuditRepository::list_filtered's "$N::type IS NULL means no
    // constraint" shape — one fixed, parameter-bound query covers every
    // combination of optional filters, so a client value can never reach the
    // query as anything but a bound parameter.
    struct Filters {
        std::optional<std::string> status;
        std::optional<std::string> user_id;
    };

    struct Page {
        std::vector<Domain::Payment> entries;
        long total{0};
    };

    Page list_filtered(const Filters& f, int limit, int offset);
};

/**
 * @brief `billing_settings` — the single-row admin-editable rate/bounds
 *        (migration 008). See Domain::BillingSettings's doc comment for why
 *        this table exists (this codebase has no other runtime-config
 *        mechanism — everything else is config.json + env, which needs a
 *        redeploy to change).
 */
class BillingSettingsRepository {
public:
    /// The seeded row always exists after migration 008 runs — a missing row
    /// is treated as a genuine server error (500 via with_repo_errors'
    /// std::exception fallback), not a 404: this isn't a resource a caller
    /// can fail to have created yet.
    Domain::BillingSettings get(bool from_primary = false);

    Domain::BillingSettings update(std::int64_t credits_per_unit,
                                   std::int64_t min_amount_cents,
                                   std::int64_t max_amount_cents);
};

}  // namespace Repositories
