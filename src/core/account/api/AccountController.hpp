/**
 * @file AccountController.hpp
 * @brief Account self-service: confirm-email, reset-password, change-email,
 *        change-password, resend-confirm.
 *
 * flask-base parity: app/account/views.py — same flows, JSON endpoints
 * instead of HTML+flash. Token routes accept the token as a path
 * segment so links in emails Just Work without query-string mangling.
 *
 * The handlers parse the request and answer; the rules are in
 * core/account/app/SelfService.
 *
 * Declarations only — the handler bodies live in AccountController.cpp
 * (compiled once into app_core; ADR 0003 as amended 2026-08-22). The route
 * macros (ADD_METHOD_TO) must stay in this header: Drogon's METHOD_LIST
 * registration is part of the class definition, and
 * The routes gate (scripts/gates) greps the *Controller.hpp headers for them.
 */

#pragma once

#include <functional>
#include <string>

#include <drogon/HttpController.h>

#include <nlohmann/json_fwd.hpp>

#include "core/account/app/SelfService.hpp"
#include "core/users/data/PgUserStore.hpp"

namespace Api {

using namespace drogon;
using json = nlohmann::json;

class AccountController : public HttpController<AccountController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AccountController::resendConfirm, "/api/v1/account/confirm-resend", Post);
    ADD_METHOD_TO(AccountController::confirm, "/api/v1/account/confirm/{1}", Post);
    ADD_METHOD_TO(AccountController::requestReset, "/api/v1/account/reset-password-request", Post);
    ADD_METHOD_TO(AccountController::applyReset, "/api/v1/account/reset-password/{1}", Post);
    ADD_METHOD_TO(AccountController::requestChangeEmail, "/api/v1/account/change-email-request", Post);
    ADD_METHOD_TO(AccountController::applyChangeEmail, "/api/v1/account/change-email/{1}", Post);
    ADD_METHOD_TO(AccountController::joinFromInvite, "/api/v1/account/join-from-invite/{1}", Post);
    ADD_METHOD_TO(AccountController::changePassword, "/api/v1/account/change-password", Post);
    METHOD_LIST_END

    // ---------------------------------------------------------------------
    // POST /api/account/confirm-resend  (auth required)
    //
    // Re-send the confirmation email for the *current* user. Idempotent:
    // even an already-confirmed user can request, but we return 200 with
    // a no-op message rather than firing a redundant token.
    // ---------------------------------------------------------------------
    void resendConfirm(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/account/confirm/{token}
    //
    // Public — the link in the email points here. Verifies token against
    // Confirm purpose, marks user confirmed.
    // ---------------------------------------------------------------------
    void confirm(const HttpRequestPtr& /*req*/,
                 std::function<void(const HttpResponsePtr&)>&& callback,
                 const std::string& token);

    // ---------------------------------------------------------------------
    // POST /api/account/reset-password-request
    //
    // Public. Body: { email }. Always returns 200 — we never reveal
    // whether the email is registered (flask-base does the same with
    // its flash message wording).
    // ---------------------------------------------------------------------
    void requestReset(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/account/reset-password/{token}
    //
    // Body: { new_password }. Verifies token, sets a fresh password hash.
    // ---------------------------------------------------------------------
    void applyReset(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& token);

    // ---------------------------------------------------------------------
    // POST /api/account/change-email-request   (auth required)
    //
    // Body: { new_email, password }. Verifies current password, mints
    // a token bearing the new_email, sends confirmation email to the
    // *new* address (not the old one — flask-base behaviour).
    // ---------------------------------------------------------------------
    void requestChangeEmail(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/account/change-email/{token}
    //
    // Verifies token, changes email atomically. Fails 409 if the new
    // address has been registered by someone else in the meantime.
    // ---------------------------------------------------------------------
    void applyChangeEmail(const HttpRequestPtr& /*req*/,
                          std::function<void(const HttpResponsePtr&)>&& callback,
                          const std::string& token);

    // ---------------------------------------------------------------------
    // POST /api/account/join-from-invite/{token}
    //
    // Public — the link in the admin invitation email points here. Verifies
    // the Invite token, sets the invitee's first password and confirms the
    // account in a single write. flask-base parity: /join-from-invite/<token>.
    // ---------------------------------------------------------------------
    void joinFromInvite(const HttpRequestPtr& req,
                        std::function<void(const HttpResponsePtr&)>&& callback,
                        const std::string& token);

    // ---------------------------------------------------------------------
    // POST /api/account/change-password   (auth required)
    //
    // Body: { old_password, new_password }. Verifies the old password
    // against the stored hash; updates the hash. Revokes every
    // refresh session of the user.
    // ---------------------------------------------------------------------
    void changePassword(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

private:
    /// The use cases wired to PostgreSQL, Redis and the mail queue.
    Account::SelfService self_service_();

    Users::PgUserUnitOfWork users_;
};

}  // namespace Api
