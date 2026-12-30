#include "modules/billing/app/PayPalWebhook.hpp"

#include <cstdint>
#include <exception>
#include <stdexcept>
#include <string_view>

#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>

#include "modules/billing/paypal/PayPalClient.hpp"
#include "platform/db/RepoErrors.hpp"

namespace Billing {

namespace {

using json = nlohmann::json;

/// A v2 refund resource has no capture id field; its "up" link points at
/// .../v2/payments/captures/{capture_id}. Anchored on "/captures/" rather than
/// on the last '/', so that a trailing slash, query or fragment cannot turn a
/// real refund into an empty id. "" when there is no such link.
std::string extract_capture_id_from_links(const json& resource) {
    if (!resource.contains("links") || !resource["links"].is_array())
        return {};
    static constexpr std::string_view kMarker = "/captures/";
    for (const auto& link : resource["links"]) {
        if (!link.is_object() || link.value("rel", std::string()) != "up")
            continue;
        const std::string href = link.value("href", std::string());
        const auto marker_pos = href.rfind(kMarker);
        if (marker_pos == std::string::npos)
            continue;
        std::string id = href.substr(marker_pos + kMarker.size());
        const auto cut = id.find_first_of("?#");
        if (cut != std::string::npos)
            id = id.substr(0, cut);
        while (!id.empty() && id.back() == '/')
            id.pop_back();
        if (!id.empty())
            return id;
    }
    return {};
}

}  // namespace

WebhookOutcome PayPalWebhook::receive(const std::map<std::string, std::string>& headers, const std::string& raw_body) {
    bool verified = false;
    try {
        verified = verify_(headers, raw_body);
    } catch (const std::exception& e) {
        // "We couldn't ask PayPal" is never conflated with "PayPal said no".
        spdlog::error("billing webhook: verify-webhook-signature API unreachable: {}", e.what());
        return WebhookOutcome::VerifierUnavailable;
    }
    if (!verified) {
        spdlog::warn("billing webhook: signature verification failed — rejecting, nothing credited/refunded");
        return WebhookOutcome::InvalidSignature;
    }

    // The body is signature-VALID but still schema-UNTRUSTED: a signed
    // "id": 12345 makes json::value() throw, so all of this is guarded.
    try {
        const json event = json::parse(raw_body);

        const std::string event_id = event.value("id", std::string());
        const std::string event_type = event.value("event_type", std::string());
        // Every verified event id is logged, acted on or not.
        spdlog::info("billing webhook: received event id={} type={}", event_id, event_type);

        if (event_type == "PAYMENT.CAPTURE.COMPLETED")
            return capture_completed_(event, event_id);
        if (event_type == "PAYMENT.CAPTURE.REFUNDED")
            return capture_refunded_(event, event_id, "refund");
        if (event_type == "PAYMENT.CAPTURE.REVERSED")
            return capture_refunded_(event, event_id, "reversal");
        spdlog::info("billing webhook: ignoring unrelated event type '{}' (event {})", event_type, event_id);
        return WebhookOutcome::Ignored;
    } catch (const std::exception& e) {
        spdlog::error("billing webhook: failed to process signature-verified event body: {}", e.what());
        return WebhookOutcome::Failed;
    }
}

WebhookOutcome PayPalWebhook::capture_completed_(const json& event, const std::string& event_id) {
    const json resource = event.value("resource", json::object());
    std::string order_id, capture_id, currency;
    std::int64_t amount_cents = 0;
    try {
        order_id = resource.at("supplementary_data").at("related_ids").at("order_id").get<std::string>();
        capture_id = resource.at("id").get<std::string>();
        currency = resource.at("amount").at("currency_code").get<std::string>();
        amount_cents = detail::parse_decimal_to_cents(resource.at("amount").at("value").get<std::string>());
    } catch (const std::exception& e) {
        spdlog::error(
            "billing webhook: malformed PAYMENT.CAPTURE.COMPLETED resource (event {}): {}", event_id, e.what());
        return WebhookOutcome::Ignored;
    }

    // Only for the failed e-mail. A lookup failure must not block the credit,
    // so it defaults to "already failed": skip the e-mail, never duplicate it.
    bool was_failed_before = true;
    try {
        const auto existing = store_.find_payment_by_order(order_id);
        was_failed_before = existing && existing->status == Domain::PaymentStatus::kFailed;
    } catch (const std::exception& e) {
        spdlog::warn("billing webhook: pre-read for email dispatch failed for order {}: {}", order_id, e.what());
    }

    try {
        const auto result = store_.credit_capture(order_id, capture_id, amount_cents, currency);
        spdlog::info("billing webhook: capture {} order {} (event {}) — credited={} balance={}",
                     capture_id,
                     order_id,
                     event_id,
                     result.credited,
                     result.balance);
        if (result.credited)
            notices_.receipt(result);
        else
            notices_.failed_if_just_transitioned(result, was_failed_before);
    } catch (const std::exception& e) {
        // An unknown order, a capture id claimed by another order or any other
        // repository anomaly: log for manual reconciliation and still ack,
        // because retrying this event cannot resolve a structural mismatch.
        spdlog::error("billing webhook: credit_capture failed for order {} capture {} (event {}): {}",
                      order_id,
                      capture_id,
                      event_id,
                      e.what());
    }
    return WebhookOutcome::Handled;
}

WebhookOutcome PayPalWebhook::capture_refunded_(const json& event,
                                                const std::string& event_id,
                                                const char* kind_label) {
    const json resource = event.value("resource", json::object());
    const std::string refund_id = resource.at("id").get<std::string>();
    // For logs and the e-mail only: refund_capture debits in the original
    // payment's currency, which PayPal never changes on a refund.
    const std::string currency = resource.at("amount").at("currency_code").get<std::string>();
    const std::int64_t amount_cents =
        detail::parse_decimal_to_cents(resource.at("amount").at("value").get<std::string>());
    const std::string capture_id = extract_capture_id_from_links(resource);
    if (capture_id.empty()) {
        spdlog::error(
            "billing webhook: PAYMENT.CAPTURE {} {} (event {}) has no resolvable capture id from its 'up' "
            "link — will retry (5xx) rather than drop it",
            kind_label,
            refund_id,
            event_id);
        throw std::runtime_error("billing webhook: unresolvable capture id for " + std::string(kind_label) + " " +
                                 refund_id);
    }

    try {
        const auto result = store_.refund_capture(capture_id, refund_id, amount_cents);
        spdlog::info("billing webhook: {} {} capture {} currency {} (event {}) — newly recorded={} balance={}",
                     kind_label,
                     refund_id,
                     capture_id,
                     currency,
                     event_id,
                     result.credited,
                     result.balance);
        notices_.refund_if_applied(result, kind_label, refund_id, amount_cents, currency);
    } catch (const Repositories::ValidationError& e) {
        // InvalidRefundAmount: out of range, or past the payment amount in
        // total (a REVERSED after a REFUNDED ends here and writes nothing). A
        // retry can never fix it, so it is acked, unlike every other failure.
        spdlog::error("billing webhook: {} {} capture {} (event {}) refused by refund_capture: {}",
                      kind_label,
                      refund_id,
                      capture_id,
                      event_id,
                      e.what());
    }
    return WebhookOutcome::Handled;
}

}  // namespace Billing
