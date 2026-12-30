#include "modules/billing/data/PgBillingStore.hpp"

#include "modules/billing/data/BillingRepository.hpp"

namespace Billing {

Domain::BillingSettings PgBillingStore::settings() {
    return Repositories::BillingSettingsRepository{}.get();
}

std::optional<Domain::Package> PgBillingStore::find_package(const std::string& id) {
    return Repositories::PackageRepository{}.find(id);
}

void PgBillingStore::create_payment(const NewPayment& payment) {
    Repositories::PaymentRepository{}.create(payment.user_id,
                                             payment.provider_order_id,
                                             payment.amount_cents,
                                             payment.currency,
                                             payment.credits_expected,
                                             payment.rate_snapshot,
                                             payment.package_id);
}

std::optional<Domain::Payment> PgBillingStore::find_payment(const std::string& id) {
    return Repositories::PaymentRepository{}.find(id, /*from_primary=*/true);
}

std::optional<Domain::Payment> PgBillingStore::find_payment_by_order(const std::string& provider_order_id) {
    return Repositories::PaymentRepository{}.find_by_order_id(provider_order_id, /*from_primary=*/true);
}

std::optional<Domain::Payment> PgBillingStore::find_owned_payment(const std::string& id, const std::string& user_id) {
    return Repositories::PaymentRepository{}.find_owned(id, user_id, /*from_primary=*/true);
}

std::int64_t PgBillingStore::balance_of(const std::string& user_id, bool from_primary) {
    return Billing::balance_of(user_id, from_primary);
}

std::vector<Domain::WalletEntry> PgBillingStore::latest_entries(const std::string& user_id, int limit) {
    return Billing::history(user_id, limit, /*offset=*/0, /*from_primary=*/true);
}

CreditResult PgBillingStore::credit_capture(const std::string& provider_order_id,
                                            const std::string& provider_capture_id,
                                            std::int64_t captured_amount_cents,
                                            const std::string& captured_currency) {
    return Billing::credit_capture(provider_order_id, provider_capture_id, captured_amount_cents, captured_currency);
}

CreditResult PgBillingStore::refund_capture(const std::string& provider_capture_id,
                                            const std::string& provider_refund_id,
                                            std::int64_t refunded_amount_cents) {
    return Billing::refund_capture(provider_capture_id, provider_refund_id, refunded_amount_cents);
}

CreditResult PgBillingStore::adjust(const std::string& user_id,
                                    std::int64_t delta_credits,
                                    const std::string& note,
                                    const std::string& admin_id) {
    return Billing::adjust(user_id, delta_credits, note, admin_id);
}

}  // namespace Billing
