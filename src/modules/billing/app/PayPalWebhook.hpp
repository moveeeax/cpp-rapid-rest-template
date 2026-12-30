/**
 * @file PayPalWebhook.hpp
 * @brief PayPal's server-to-server notifications: check the signature, then
 *        credit or debit the wallet. No HTTP and no SQL here; the controller
 *        turns the outcome into a status code.
 *
 *   - The signature is checked against the RAW body before that body is ever
 *     parsed as trusted JSON.
 *   - PayPal retries any non-2xx for days, so "handled" and "deliberately
 *     ignored" are both 200, and everything that a retry could fix is Failed
 *     (5xx). Nothing past signature verification throws a std::exception out
 *     of receive(): an uncaught one in the handler takes the process down.
 *   - PAYMENT.CAPTURE.REVERSED (PayPal claws a capture back: chargeback,
 *     dispute, risk) is handled exactly like PAYMENT.CAPTURE.REFUNDED. The two
 *     carry distinct refund ids, and refund_capture's idempotency row plus its
 *     cumulative cap stop them from debiting past the payment amount.
 *
 * Known limitations: PAYMENT.CAPTURE.DENIED is not handled, and a voided
 * refund has no PayPal v2 event at all, so the debit stays applied.
 */

#pragma once

#include <functional>
#include <map>
#include <string>
#include <utility>

#include <nlohmann/json_fwd.hpp>

#include "modules/billing/app/Notices.hpp"
#include "modules/billing/data/BillingStore.hpp"

namespace Billing {

enum class WebhookOutcome {
    Handled,              // 200
    Ignored,              // 200: nothing for this service to do
    InvalidSignature,     // 401: nothing was credited or debited
    VerifierUnavailable,  // 5xx: PayPal could not be asked, so it should retry
    Failed,               // 5xx: verified but not processed, so it should retry
};

/// PayPalClient::verify_webhook_signature: false means "PayPal said no", a
/// throw means "PayPal could not be asked".
using SignatureCheck =
    std::function<bool(const std::map<std::string, std::string>& headers, const std::string& raw_body)>;

class PayPalWebhook {
public:
    PayPalWebhook(BillingStore& store, Notices& notices, SignatureCheck verify)
        : store_(store), notices_(notices), verify_(std::move(verify)) {}

    WebhookOutcome receive(const std::map<std::string, std::string>& headers, const std::string& raw_body);

private:
    /// PAYMENT.CAPTURE.COMPLETED: the only signal when the buyer never came
    /// back, and the resolution of a capture that was PENDING at return time.
    /// A capture already credited by the return flow is a no-op.
    WebhookOutcome capture_completed_(const nlohmann::json& event, const std::string& event_id);

    /// Refund or reversal (@p kind_label, for logs and the e-mail). Except for
    /// an amount refund_capture refuses, failures are thrown, so that a debit
    /// is never acknowledged and lost — including an unknown capture id, which
    /// happens when this overtakes CAPTURE.COMPLETED.
    WebhookOutcome capture_refunded_(const nlohmann::json& event, const std::string& event_id, const char* kind_label);

    BillingStore& store_;
    Notices& notices_;
    SignatureCheck verify_;
};

}  // namespace Billing
