/**
 * @file AccountController.cpp
 * @brief Bodies for src/core/account/api/AccountController.hpp — compiled once into
 *        app_core. The per-route flow contracts (idempotency, enumeration
 *        stance, one-shot token rules) are documented on the declarations
 *        in the header.
 */

#include "core/account/api/AccountController.hpp"

#include <nlohmann/json.hpp>

#include "core/account/api/AccountRequests.hpp"
#include "core/account/data/UsedTokenRepository.hpp"
#include "core/users/emails/AccountEmails.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/Validation.hpp"
#include "platform/security/Auth.hpp"
#include "platform/security/SessionStore.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

void AccountController::resendConfirm(const HttpRequestPtr& req,
                                      std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    with_repo_errors(callback, "resendConfirm", [&] {
        const bool sent = self_service_().resend_confirmation(principal->subject);
        callback(Response::ok({{"message", sent ? "confirmation email sent" : "already confirmed"}}));
    });
}

void AccountController::confirm(const HttpRequestPtr& /*req*/,
                                std::function<void(const HttpResponsePtr&)>&& callback,
                                const std::string& token) {
    with_repo_errors(callback, "confirm", [&] {
        self_service_().confirm(token);
        callback(Response::ok({{"message", "Account confirmed"}}));
    });
}

void AccountController::requestReset(const HttpRequestPtr& req,
                                     std::function<void(const HttpResponsePtr&)>&& callback) {
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto email = parse_reset_request(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "requestReset", [&] {
        self_service_().request_password_reset(email);
        callback(Response::ok({{"message", "If that email is registered, a reset link is on its way."}}));
    });
}

void AccountController::applyReset(const HttpRequestPtr& req,
                                   std::function<void(const HttpResponsePtr&)>&& callback,
                                   const std::string& token) {
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto new_password = parse_new_password(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "applyReset", [&] {
        self_service_().reset_password(token, new_password);
        callback(Response::ok({{"message", "Password updated"}}));
    });
}

void AccountController::requestChangeEmail(const HttpRequestPtr& req,
                                           std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto request = parse_email_change(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "requestChangeEmail", [&] {
        self_service_().request_email_change(principal->subject, request.password, request.new_email);
        callback(Response::ok({{"message", "Confirmation email sent to the new address."}}));
    });
}

void AccountController::applyChangeEmail(const HttpRequestPtr& /*req*/,
                                         std::function<void(const HttpResponsePtr&)>&& callback,
                                         const std::string& token) {
    with_repo_errors(callback, "applyChangeEmail", [&] {
        self_service_().change_email(token);
        callback(Response::ok({{"message", "Email updated"}}));
    });
}

void AccountController::joinFromInvite(const HttpRequestPtr& req,
                                       std::function<void(const HttpResponsePtr&)>&& callback,
                                       const std::string& token) {
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto new_password = parse_new_password(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "joinFromInvite", [&] {
        self_service_().accept_invite(token, new_password);
        callback(Response::ok({{"message", "Account ready — you can now sign in."}}));
    });
}

void AccountController::changePassword(const HttpRequestPtr& req,
                                       std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_PRINCIPAL(req, callback, principal);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto request = parse_password_change(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "changePassword", [&] {
        self_service_().change_password(principal->subject, request.old_password, request.new_password);
        callback(Response::ok({{"message", "Password updated"}}));
    });
}

Account::SelfService AccountController::self_service_() {
    const auto& config = Security::Auth::get().config();
    Account::Ports ports;
    ports.claim_token = [](const std::string& token_hash, int ttl_sec) {
        return Repositories::UsedTokenRepository{}.claim(token_hash, ttl_sec);
    };
    ports.revoke_sessions = [&config](const std::string& user_id) {
        Security::Sessions::revoke_all(config.cookies, user_id);
    };
    ports.send_confirm = [](const Domain::User& user) { Email::AccountEmails::send_confirm(user); };
    ports.send_reset = [](const Domain::User& user) { Email::AccountEmails::send_reset(user); };
    ports.send_change_email = [](const Domain::User& user, const std::string& new_email) {
        Email::AccountEmails::send_change_email(user, new_email);
    };
    return Account::SelfService(users_, std::move(ports), config.jwt_secret);
}

}  // namespace Api
