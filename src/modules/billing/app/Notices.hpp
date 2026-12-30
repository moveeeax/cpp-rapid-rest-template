/**
 * @file Notices.hpp
 * @brief Which billing e-mail a wallet write calls for, and with what in it.
 *
 * Every method runs AFTER the wallet call has returned (and so committed) and
 * never throws a std::exception: a missing user, a missing payment or a mail
 * failure cannot affect the credit, refund or failure already recorded.
 */

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "core/users/domain/User.hpp"
#include "modules/billing/data/BillingStore.hpp"

namespace Billing {

struct NoticePorts {
    std::function<std::optional<Domain::User>(const std::string& user_id)> find_user;
    std::function<void(const Domain::User&,
                       const std::string& package_title,
                       std::int64_t amount_cents,
                       const std::string& currency,
                       std::int64_t credits,
                       std::int64_t new_balance,
                       const std::string& payment_id,
                       const std::string& date)>
        send_receipt;
    std::function<void(const Domain::User&,
                       std::int64_t amount_cents,
                       const std::string& currency,
                       const std::string& reason,
                       const std::string& date)>
        send_failed;
    std::function<void(const Domain::User&,
                       const std::string& kind_label,
                       std::int64_t amount_cents,
                       const std::string& currency,
                       std::int64_t credits_deducted,
                       std::int64_t new_balance,
                       const std::string& payment_id,
                       const std::string& date)>
        send_refund;
};

class Notices {
public:
    Notices(BillingStore& store, NoticePorts ports) : store_(store), ports_(std::move(ports)) {}

    /// Receipt for a payment that was JUST credited (result.credited == true).
    void receipt(const CreditResult& result);

    /**
     * @brief Failed-payment e-mail, once, at the amount/currency-mismatch
     *        transition credit_capture performs internally.
     *
     * CreditResult can't tell "this call just failed the payment" from
     * "already captured or failed before this call". @p was_failed_before is
     * the caller's own read of the status from BEFORE credit_capture: if the
     * payment was already 'failed', nothing is sent.
     *
     * Known race (accepted): the return-flow capture and a concurrent webhook
     * can both read "not yet failed" and both send. A rare double e-mail, not
     * a money problem.
     */
    void failed_if_just_transitioned(const CreditResult& result, bool was_failed_before);

    /**
     * @brief Refund/reversal e-mail, only when the refund debited the wallet on
     *        THIS call. CreditResult::credited is also true for a refund that
     *        was recorded but skipped (insufficient balance, zero credits);
     *        only the ledger tells them apart.
     * @param kind_label "refund" or "reversal".
     */
    void refund_if_applied(const CreditResult& result,
                           const std::string& kind_label,
                           const std::string& provider_refund_id,
                           std::int64_t refunded_amount_cents,
                           const std::string& currency);

private:
    /// Empty (and logged) when there is nobody to write to.
    std::optional<Domain::User> recipient_(const std::string& user_id);
    /// The catalogue title for a package purchase, else "Custom top-up".
    std::string package_title_(const Domain::Payment& payment);

    BillingStore& store_;
    NoticePorts ports_;
};

}  // namespace Billing
