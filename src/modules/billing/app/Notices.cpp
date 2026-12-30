#include "modules/billing/app/Notices.hpp"

#include <exception>

#include <spdlog/spdlog.h>

#include "platform/utils/Time.hpp"

namespace Billing {

namespace {

std::string now_iso8601() {
    return Utils::Time::epoch_to_iso8601(Utils::Time::now_epoch_seconds());
}

/// The customer-facing sentence for credit_capture's internal failure_reason.
/// Only the e-mail is translated; payments.failure_reason keeps the diagnostic.
std::string friendly_failure_reason(const std::string& internal_reason) {
    if (internal_reason.find("mismatch") != std::string::npos)
        return "The payment amount didn't match your order, so it was declined. You were not charged.";
    return "We couldn't verify your payment, so it was declined. You were not charged.";
}

}  // namespace

std::optional<Domain::User> Notices::recipient_(const std::string& user_id) {
    try {
        auto u = ports_.find_user(user_id);
        if (!u)
            spdlog::warn("billing email: user {} not found — skipping", user_id);
        return u;
    } catch (const std::exception& e) {
        spdlog::warn("billing email: failed to load user {}: {}", user_id, e.what());
        return std::nullopt;
    }
}

std::string Notices::package_title_(const Domain::Payment& payment) {
    if (!payment.package_id)
        return "Custom top-up";
    try {
        auto pkg = store_.find_package(*payment.package_id);
        if (pkg)
            return pkg->title;
    } catch (const std::exception& e) {
        spdlog::warn("billing email: failed to load package {} for title: {}", *payment.package_id, e.what());
    }
    return "Custom top-up";
}

void Notices::receipt(const CreditResult& result) {
    try {
        auto payment = store_.find_payment(result.payment_id);
        if (!payment) {
            spdlog::warn("billing email: payment {} not found for receipt", result.payment_id);
            return;
        }
        auto user = recipient_(payment->user_id);
        if (!user)
            return;
        ports_.send_receipt(*user,
                            package_title_(*payment),
                            payment->amount_cents,
                            payment->currency,
                            payment->credits_expected,
                            result.balance,
                            payment->id,
                            now_iso8601());
    } catch (const std::exception& e) {
        spdlog::warn("billing email: failed to dispatch receipt for payment {}: {}", result.payment_id, e.what());
    }
}

void Notices::failed_if_just_transitioned(const CreditResult& result, bool was_failed_before) {
    if (was_failed_before)
        return;
    try {
        auto payment = store_.find_payment(result.payment_id);
        if (!payment || payment->status != Domain::PaymentStatus::kFailed)
            return;  // credited=false but not a failed transition (e.g. a concurrent duplicate) — nothing to send.
        auto user = recipient_(payment->user_id);
        if (!user)
            return;
        ports_.send_failed(*user,
                           payment->amount_cents,
                           payment->currency,
                           friendly_failure_reason(payment->failure_reason.value_or("payment could not be verified")),
                           now_iso8601());
    } catch (const std::exception& e) {
        spdlog::warn(
            "billing email: failed to dispatch failed-payment email for payment {}: {}", result.payment_id, e.what());
    }
}

void Notices::refund_if_applied(const CreditResult& result,
                                const std::string& kind_label,
                                const std::string& provider_refund_id,
                                std::int64_t refunded_amount_cents,
                                const std::string& currency) {
    if (!result.credited)
        return;  // a redelivery of an already-seen refund id — never a new email.
    try {
        auto payment = store_.find_payment(result.payment_id);
        if (!payment)
            return;
        // A skipped attempt writes no wallet_entries row, so a bounded scan of
        // the newest ones right after the write tells whether money moved.
        std::optional<Domain::WalletEntry> entry;
        for (const auto& e : store_.latest_entries(payment->user_id, /*limit=*/10)) {
            if (e.kind == Domain::WalletEntryKind::kRefund && e.reference == provider_refund_id) {
                entry = e;
                break;
            }
        }
        if (!entry)
            return;  // durably recorded but skipped (insufficient balance / zero credits) — no debit happened.
        auto user = recipient_(payment->user_id);
        if (!user)
            return;
        ports_.send_refund(*user,
                           kind_label == "reversal" ? "Reversal" : "Refund",
                           refunded_amount_cents,
                           currency,
                           /*credits_deducted=*/-entry->delta_credits,
                           result.balance,
                           payment->id,
                           now_iso8601());
    } catch (const std::exception& e) {
        spdlog::warn("billing email: failed to dispatch refund email for payment {}: {}", result.payment_id, e.what());
    }
}

}  // namespace Billing
