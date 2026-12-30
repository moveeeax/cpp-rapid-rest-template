/**
 * @file PgBillingStore.hpp
 * @brief BillingStore over the billing repositories and the wallet.
 */

#pragma once

#include "modules/billing/data/BillingStore.hpp"

namespace Billing {

class PgBillingStore : public BillingStore {
public:
    Domain::BillingSettings settings() override;
    std::optional<Domain::Package> find_package(const std::string& id) override;
    void create_payment(const NewPayment& payment) override;
    std::optional<Domain::Payment> find_payment(const std::string& id) override;
    std::optional<Domain::Payment> find_payment_by_order(const std::string& provider_order_id) override;
    std::optional<Domain::Payment> find_owned_payment(const std::string& id, const std::string& user_id) override;
    std::int64_t balance_of(const std::string& user_id, bool from_primary) override;
    std::vector<Domain::WalletEntry> latest_entries(const std::string& user_id, int limit) override;
    CreditResult credit_capture(const std::string& provider_order_id,
                                const std::string& provider_capture_id,
                                std::int64_t captured_amount_cents,
                                const std::string& captured_currency) override;
    CreditResult refund_capture(const std::string& provider_capture_id,
                                const std::string& provider_refund_id,
                                std::int64_t refunded_amount_cents) override;
    CreditResult adjust(const std::string& user_id,
                        std::int64_t delta_credits,
                        const std::string& note,
                        const std::string& admin_id) override;
};

}  // namespace Billing
