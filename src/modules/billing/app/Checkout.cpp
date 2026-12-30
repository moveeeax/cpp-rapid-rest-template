#include "modules/billing/app/Checkout.hpp"

#include <exception>

#include <spdlog/spdlog.h>

#include "modules/billing/domain/Money.hpp"
#include "platform/db/RepoErrors.hpp"
#include "platform/http/PathNormalize.hpp"

namespace Billing {

namespace {

using Repositories::ConflictError;
using Repositories::NotFoundError;
using Repositories::ValidationError;

}  // namespace

Limits Checkout::limits() {
    try {
        const auto s = store_.settings();
        return {s.credits_per_unit, s.min_amount_cents, s.max_amount_cents};
    } catch (const std::exception& e) {
        spdlog::warn("billing_limits: billing_settings row unavailable, falling back to config: {}", e.what());
    }
    return ports_.configured_limits();
}

Checkout::Plan Checkout::plan_(const TopupRequest& request) {
    const Limits bounds = limits();
    Plan plan;
    plan.rate_snapshot = bounds.credits_per_unit;

    const bool has_package = request.package_id.has_value();
    if (has_package == request.has_amount)
        throw ValidationError("invalid_topup_request", "Provide exactly one of package_id or amount_cents");

    if (has_package) {
        if (!Api::is_valid_uuid(*request.package_id))
            throw ValidationError("invalid_uuid", "package_id is not a valid UUID");
        const auto pkg = store_.find_package(*request.package_id);
        if (!pkg || !pkg->active)
            throw NotFoundError("billing_package");
        plan.package_id = pkg->id;
        plan.amount_cents = pkg->amount_cents;
        // Frozen exactly as priced by the admin catalogue — never re-derived
        // from the current per-unit rate.
        plan.credits_expected = pkg->credits;
    } else {
        if (!request.amount_cents)
            throw ValidationError("not_integer", "amount_cents must be an integer");
        plan.amount_cents = *request.amount_cents;
        // Integer math only — see Billing::refund_capture's identical rule. The
        // amount is the caller's, not yet range-checked: it must not wrap.
        const auto credits = mul_div(plan.amount_cents, plan.rate_snapshot, 100);
        if (!credits)
            throw ValidationError("amount_out_of_range", "amount_cents cannot be converted at the current rate");
        plan.credits_expected = *credits;
    }

    // Guard BEFORE the provider order is created: integer division can floor a
    // small-but-in-range amount to 0 credits at a low rate, and
    // payments.credits_expected has CHECK (> 0), so the insert would fail with
    // the order already placed and nothing here pointing back at it.
    if (plan.credits_expected <= 0)
        throw ValidationError("credits_too_small", "amount too small for the current rate");

    if (plan.amount_cents <= 0 || plan.amount_cents < bounds.min_amount_cents ||
        plan.amount_cents > bounds.max_amount_cents) {
        const char* code = has_package ? "package_price_out_of_range" : "amount_out_of_range";
        throw ValidationError(code,
                              "amount_cents must be between " + std::to_string(bounds.min_amount_cents) + " and " +
                                  std::to_string(bounds.max_amount_cents));
    }
    return plan;
}

PayPalOrder Checkout::topup(const std::string& user_id, const TopupRequest& request, const OrderSettings& settings) {
    const Plan plan = plan_(request);

    // reference_id is for reconciliation on PayPal's dashboard only: it is
    // never read back and never influences the credited amount.
    const std::string reference = "topup:" + user_id;
    auto order =
        ports_.create_order(plan.amount_cents, settings.currency, reference, settings.return_url, settings.cancel_url);

    store_.create_payment({user_id,
                           order.order_id,
                           plan.amount_cents,
                           settings.currency,
                           plan.credits_expected,
                           plan.rate_snapshot,
                           plan.package_id});
    return order;
}

CaptureOutcome Checkout::capture(const std::string& user_id, const std::string& order_id) {
    // Primary: a capture moments after top-up (the common case) must not 404
    // because of replica lag.
    const auto payment = store_.find_payment_by_order(order_id);
    if (!payment)
        throw NotFoundError("payment");
    // SECURITY: order_id comes straight from the request body. Somebody else's
    // order must never reach the provider or the wallet, and the answer is the
    // same 404 as for an unknown one.
    const auto owned = store_.find_owned_payment(payment->id, user_id);
    if (!owned)
        throw NotFoundError("payment");

    if (owned->status == Domain::PaymentStatus::kCaptured) {
        // Never a second provider capture for an order already captured here:
        // PayPal treats that as an error, not as a no-op.
        return {false, store_.balance_of(user_id, /*from_primary=*/true), "captured", false, std::nullopt};
    }
    if (owned->status == Domain::PaymentStatus::kFailed || owned->status == Domain::PaymentStatus::kRefunded)
        throw ConflictError("payment_not_capturable", "This payment is " + owned->status + " and cannot be captured");

    PayPalCapture cap;
    try {
        cap = ports_.capture_order(order_id);
    } catch (const std::exception& e) {
        // "Buyer hasn't approved this order yet" is an expected condition (a
        // client racing the approve redirect), not a server fault.
        if (std::string(e.what()).find("ORDER_NOT_APPROVED") != std::string::npos)
            throw ConflictError("order_not_approved", "This PayPal order has not been approved yet");
        throw;
    }

    if (cap.status != "COMPLETED") {
        // PayPal answers 2xx for PENDING and DECLINED captures too. Crediting
        // either would hand out credits for money that may never settle; the
        // webhook resolves the payment once PayPal reaches a final state.
        return {false, store_.balance_of(user_id, /*from_primary=*/false), cap.status, true, std::nullopt};
    }

    const auto result = store_.credit_capture(order_id, cap.capture_id, cap.amount_cents, cap.currency);
    return {result.credited, result.balance, "captured", false, result};
}

void Checkout::after_capture(const CreditResult& result) {
    spdlog::info(
        "billing capture: payment {} credited={} balance={}", result.payment_id, result.credited, result.balance);
    // capture() only credits a payment it saw as neither failed, captured nor
    // refunded, so a 'failed' status now is this call's own transition.
    if (result.credited)
        notices_.receipt(result);
    else
        notices_.failed_if_just_transitioned(result, /*was_failed_before=*/false);
}

}  // namespace Billing
