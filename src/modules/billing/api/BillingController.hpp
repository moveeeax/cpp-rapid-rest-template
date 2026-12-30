/**
 * @file BillingController.hpp
 * @brief User-facing billing API: browse packages, top up (PayPal checkout),
 *        capture a return-flow order, and read your own wallet.
 * @details Every handler: module guard (require_billing_enabled) →
 *          API_REQUIRE_PRINCIPAL → parse (BillingRequests) → use case
 *          (app/Checkout, app/PayPalWebhook) → answer. Credit changes go only
 *          through Billing::Wallet, and PayPal is only reached through
 *          Billing::PayPalClient, whose install_for_testing() seam keeps the
 *          controller tests off the network.
 *
 * Declarations only — the handler bodies live in BillingController.cpp
 * (compiled once into app_core; ADR 0003 as amended 2026-08-22). The route
 * macros (ADD_METHOD_TO) must stay in this header: Drogon's METHOD_LIST
 * registration is part of the class definition, and
 * The routes gate (scripts/gates) greps the *Controller.hpp headers for them.
 *
 * Security invariants (enforced in app/Checkout, stated there):
 *   - capture verifies order ownership before PayPal or the wallet is touched.
 *   - topup computes credits server-side only.
 *   - GET .../wallet takes no user-id parameter of any kind — it always
 *     reads the authenticated principal's own wallet.
 *
 * POST .../paypal/webhook — PayPal server-to-server notification, NOT a
 * user request:
 *   - Public (modules/billing/Module.cpp + config/config.json
 *     api.public_paths — BOTH, see that file's comment on why the config key
 *     overrides rather than merges) and CSRF-exempt by construction:
 *     Security::Csrf::passes() short-circuits on an empty access cookie, and
 *     PayPal never presents one (see Middleware.hpp / Csrf.hpp) — no
 *     path-based exemption needed.
 *   - It does not use with_repo_errors: there is no REST-shaped caller to hand
 *     a 4xx to. app/PayPalWebhook documents the 200/401/5xx rules.
 */

#pragma once

#include <functional>

#include <drogon/HttpController.h>

#include <nlohmann/json_fwd.hpp>

#include "core/users/domain/User.hpp"
#include "modules/billing/app/Checkout.hpp"
#include "modules/billing/app/Notices.hpp"
#include "modules/billing/data/PgBillingStore.hpp"
#include "modules/billing/data/Wallet.hpp"
#include "modules/billing/domain/Billing.hpp"

namespace Api {

using namespace drogon;
using json = nlohmann::json;

class BillingController : public HttpController<BillingController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(BillingController::listPackages, "/api/v1/billing/packages", Get);
    ADD_METHOD_TO(BillingController::getWallet, "/api/v1/billing/wallet", Get);
    ADD_METHOD_TO(BillingController::topup, "/api/v1/billing/topup", Post);
    ADD_METHOD_TO(BillingController::capture, "/api/v1/billing/capture", Post);
    ADD_METHOD_TO(BillingController::paypalWebhook, "/api/v1/billing/paypal/webhook", Post);
    METHOD_LIST_END

    // ── GET /api/v1/billing/packages ──────────────────────────────────────
    // Also returns the current per-unit rate and the custom-amount bounds —
    // a custom-amount input validates client-side against these, and the
    // client has no other way to learn them (they're never guessable from
    // the package list alone: a package's own price/credits ratio can
    // legitimately differ from the generic rate — see topup's doc comment).
    void listPackages(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ── GET /api/v1/billing/wallet ────────────────────────────────────────
    // No user-id parameter of any kind is accepted — always the caller's own
    // wallet, resolved solely from the authenticated principal.
    void getWallet(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ── POST /api/v1/billing/topup ────────────────────────────────────────
    void topup(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ── POST /api/v1/billing/capture ──────────────────────────────────────
    void capture(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ── POST /api/v1/billing/paypal/webhook ─────────────────────────────────
    // PayPal server-to-server notification. Public, unauthenticated, CSRF-
    // exempt by construction (see the file comment). 401 for a bad signature,
    // 5xx when PayPal should retry, 200 otherwise (app/PayPalWebhook).
    //
    // Known limitation besides those listed there: the admin payments list's
    // ?status= filter is parameter-bound but not allow-list validated — an
    // unknown status value returns an empty page rather than a 400.
    void paypalWebhook(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

private:
    /// Gate a billing-module handler: when the module is off
    /// (BILLING_ENABLED=false, the default) the whole surface answers 404
    /// instead of a 500 against missing tables/credentials. Kept
    /// controller-local because Guards.hpp has no generic per-module
    /// variant. Returns false
    /// after responding — callers `if (!require_billing_enabled(callback))
    /// return;`.
    static bool require_billing_enabled(const std::function<void(const HttpResponsePtr&)>& callback);

    // Strips `created_by` (an admin's raw UUID on adjustment rows) before a
    // wallet_entries row is ever handed to an end user — Domain::to_json
    // includes it for internal/admin views, but this endpoint is user-facing.
    static json public_wallet_entry(const Domain::WalletEntry& e);

    static Billing::NoticePorts email_ports_();
    Billing::Checkout checkout_();

    Billing::PgBillingStore store_;
    Billing::Notices notices_{store_, email_ports_()};
};

}  // namespace Api
