/**
 * @file BillingController.cpp
 * @brief Bodies for src/modules/billing/api/BillingController.hpp — compiled once into
 *        app_core. The rules are in src/modules/billing/app/; here requests
 *        are parsed, a use case is called and its result is answered.
 */

#include "modules/billing/api/BillingController.hpp"

#include <cstdint>
#include <map>
#include <utility>

#include <nlohmann/json.hpp>

#include "core/users/data/UserRepository.hpp"
#include "modules/billing/Enabled.hpp"
#include "modules/billing/api/BillingRequests.hpp"
#include "modules/billing/app/PayPalWebhook.hpp"
#include "modules/billing/data/BillingRepository.hpp"
#include "modules/billing/emails/BillingEmails.hpp"
#include "modules/billing/paypal/PayPalClient.hpp"
#include "platform/config/Config.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/RequestUtils.hpp"
#include "platform/http/Validation.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

void BillingController::listPackages(const HttpRequestPtr& req,
                                     std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    with_repo_errors(callback, "billing listPackages", [&] {
        Repositories::PackageRepository repo;
        const auto limits = checkout_().limits();
        callback(Response::ok({{"data", to_json_array(repo.list_active())},
                               {"credits_per_unit", limits.credits_per_unit},
                               {"min_amount_cents", limits.min_amount_cents},
                               {"max_amount_cents", limits.max_amount_cents}}));
    });
}

void BillingController::getWallet(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    const auto page = parse_page_params(req, /*default_limit=*/20, /*max_limit=*/100);
    with_repo_errors(callback, "billing getWallet", [&] {
        const auto balance = Billing::balance_of(principal->subject);
        auto hist = Billing::history(principal->subject, page.limit, page.offset);
        json data = json::array();
        for (const auto& e : hist)
            data.push_back(public_wallet_entry(e));
        callback(Response::ok(
            {{"data", {{"balance", balance}, {"history", data}}}, {"limit", page.limit}, {"offset", page.offset}}));
    });
}

void BillingController::topup(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;

    const auto request = parse_topup(body);

    auto& cfg = Config::get();
    const Billing::OrderSettings settings{cfg.get<std::string>("billing.currency", "BILLING_CURRENCY", "USD"),
                                          cfg.get<std::string>("billing.paypal.return_url", "PAYPAL_RETURN_URL", ""),
                                          cfg.get<std::string>("billing.paypal.cancel_url", "PAYPAL_CANCEL_URL", "")};

    with_repo_errors(callback, "billing topup", [&] {
        const auto order = checkout_().topup(principal->subject, request, settings);
        // Only the order id (needed for /capture) and the approve URL: the
        // client never sees or supplies a credit count here.
        callback(Response::created({{"data", {{"order_id", order.order_id}, {"approve_url", order.approve_url}}}}));
    });
}

void BillingController::capture(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto order_id = parse_capture_order_id(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }

    auto checkout = checkout_();
    // Set only when the wallet was asked to credit, and consumed once the
    // response is on the wire: a side effect inside the guarded lambda that
    // threw after callback() would answer twice (see HandlerSupport.hpp).
    std::optional<Billing::CreditResult> settled;

    with_repo_errors(
        callback,
        "billing capture",
        [&] {
            const auto outcome = checkout.capture(principal->subject, order_id);
            json data = {{"credited", outcome.credited}, {"balance", outcome.balance}, {"status", outcome.status}};
            if (outcome.pending)
                data["pending"] = true;
            callback(Response::ok({{"data", data}}));
            settled = outcome.settled;
        },
        [&] {
            if (settled)
                checkout.after_capture(*settled);
        });
}

void BillingController::paypalWebhook(const HttpRequestPtr& req,
                                      std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;

    // RAW body, exactly as received: nothing may re-serialize it before the
    // signature has been verified.
    const std::string raw_body(req->body());
    Billing::PayPalWebhook webhook(
        store_, notices_, [](const std::map<std::string, std::string>& headers, const std::string& body) {
            return Billing::PayPalClient::get().verify_webhook_signature(headers, body);
        });

    switch (webhook.receive(collect_paypal_headers(req), raw_body)) {
        case Billing::WebhookOutcome::Handled:
            callback(Response::ok({{"data", {{"handled", true}}}}));
            return;
        case Billing::WebhookOutcome::Ignored:
            callback(Response::ok({{"data", {{"handled", false}}}}));
            return;
        case Billing::WebhookOutcome::InvalidSignature:
            callback(ErrorResponse::unauthorized("invalid_signature"));
            return;
        case Billing::WebhookOutcome::VerifierUnavailable:
        case Billing::WebhookOutcome::Failed:
            callback(ErrorResponse::internal_error());
            return;
    }
}

bool BillingController::require_billing_enabled(const std::function<void(const HttpResponsePtr&)>& callback) {
    if (Core::billing_enabled())
        return true;
    callback(ErrorResponse::not_found("billing"));
    return false;
}

json BillingController::public_wallet_entry(const Domain::WalletEntry& e) {
    return json{
        {"id", e.id},
        {"user_id", e.user_id},
        {"delta_credits", e.delta_credits},
        {"kind", e.kind},
        {"reference", e.reference},
        {"note", e.note},
        {"created_at", e.created_at},
    };
}

Billing::NoticePorts BillingController::email_ports_() {
    Billing::NoticePorts ports;
    ports.find_user = [](const std::string& user_id) { return Repositories::UserRepository{}.find(user_id); };
    ports.send_receipt = &Email::BillingEmails::receipt;
    ports.send_failed = &Email::BillingEmails::failed;
    ports.send_refund = &Email::BillingEmails::refund;
    return ports;
}

Billing::Checkout BillingController::checkout_() {
    Billing::CheckoutPorts ports;
    // Config::parse_env_value<T> has no std::int64_t specialization and would
    // silently give 0, so money values are read as long and widened.
    ports.configured_limits = [] {
        auto& cfg = Config::get();
        return Billing::Limits{
            static_cast<std::int64_t>(cfg.get<long>("billing.credits_per_unit", "BILLING_CREDITS_PER_UNIT", 100)),
            static_cast<std::int64_t>(cfg.get<long>("billing.min_amount_cents", "BILLING_MIN_AMOUNT_CENTS", 100)),
            static_cast<std::int64_t>(cfg.get<long>("billing.max_amount_cents", "BILLING_MAX_AMOUNT_CENTS", 100000))};
    };
    ports.create_order = [](std::int64_t amount_cents,
                            const std::string& currency,
                            const std::string& reference,
                            const std::string& return_url,
                            const std::string& cancel_url) {
        return Billing::PayPalClient::get().create_order(amount_cents, currency, reference, return_url, cancel_url);
    };
    ports.capture_order = [](const std::string& order_id) {
        return Billing::PayPalClient::get().capture_order(order_id);
    };
    return Billing::Checkout(store_, notices_, std::move(ports));
}

}  // namespace Api
