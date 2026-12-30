/**
 * @file BillingStore.hpp
 * @brief What the billing use cases need from storage. PgBillingStore is the
 *        Postgres implementation; unit tests use an in-memory one.
 *
 * Every method is one repository or wallet call with its own transaction, so
 * a use case never widens a transaction boundary. "primary" in a comment means
 * the read must not come from a lagging replica.
 */

#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "modules/billing/data/Wallet.hpp"
#include "modules/billing/domain/Billing.hpp"

namespace Billing {

/// A `payments` row before it is written.
struct NewPayment {
    std::string user_id;
    std::string provider_order_id;
    std::int64_t amount_cents{0};
    std::string currency;
    std::int64_t credits_expected{0};
    std::int64_t rate_snapshot{0};
    std::optional<std::string> package_id;
};

class BillingStore {
public:
    virtual ~BillingStore() = default;

    /// Throws when the settings row cannot be read.
    virtual Domain::BillingSettings settings() = 0;
    virtual std::optional<Domain::Package> find_package(const std::string& id) = 0;

    virtual void create_payment(const NewPayment& payment) = 0;
    /// Primary.
    virtual std::optional<Domain::Payment> find_payment(const std::string& id) = 0;
    /// Primary.
    virtual std::optional<Domain::Payment> find_payment_by_order(const std::string& provider_order_id) = 0;
    /// Primary. Empty when the payment belongs to somebody else.
    virtual std::optional<Domain::Payment> find_owned_payment(const std::string& id, const std::string& user_id) = 0;

    virtual std::int64_t balance_of(const std::string& user_id, bool from_primary) = 0;
    /// Primary, newest first.
    virtual std::vector<Domain::WalletEntry> latest_entries(const std::string& user_id, int limit) = 0;

    /// Contracts of the three writes: see Wallet.hpp.
    virtual CreditResult credit_capture(const std::string& provider_order_id,
                                        const std::string& provider_capture_id,
                                        std::int64_t captured_amount_cents,
                                        const std::string& captured_currency) = 0;
    virtual CreditResult refund_capture(const std::string& provider_capture_id,
                                        const std::string& provider_refund_id,
                                        std::int64_t refunded_amount_cents) = 0;
    virtual CreditResult adjust(const std::string& user_id,
                                std::int64_t delta_credits,
                                const std::string& note,
                                const std::string& admin_id) = 0;
};

}  // namespace Billing
