/**
 * @file AuthController.cpp
 * @brief Bodies for src/core/auth/api/AuthController.hpp — compiled once into
 *        app_core. Contract and flask-base parity notes are documented on
 *        the declarations in the header.
 */

#include "core/auth/api/AuthController.hpp"

#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>

#include "core/auth/api/AuthRequests.hpp"
#include "core/users/emails/AccountEmails.hpp"
#include "platform/cache/Cache.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/Validation.hpp"
#include "platform/security/Audit.hpp"
#include "platform/security/Auth.hpp"
#include "platform/security/RateLimit.hpp"
#include "platform/security/SessionStore.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

namespace {

HttpResponsePtr with_session_cookies(const json& body, const Identity::TokenPair& tokens) {
    auto http = Response::ok(body);
    Security::Auth::set_session_cookies(http, Security::Auth::get().config().cookies, tokens.access, tokens.refresh);
    return http;
}

std::string refresh_token_of(const HttpRequestPtr& req) {
    return Security::Auth::extract_refresh_token(req, Security::Auth::get().config().cookies);
}

}  // namespace

void AuthController::registerUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto request = parse_registration(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "register", [&] {
        const auto created = sign_in_(req).register_user(request);
        callback(Response::created(
            {{"user", json(created)}, {"message", "Account created. Check your email for the confirmation link."}}));
    });
}

void AuthController::login(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto credentials = parse_credentials(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "login", [&] {
        const auto session = sign_in_(req).login(credentials.email, credentials.password);
        callback(with_session_cookies({{"user", json(session.user)}}, session.tokens));
    });
}

void AuthController::logout(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    with_repo_errors(callback, "logout", [&] {
        sign_in_(req).logout(refresh_token_of(req));
        callback(with_session_cookies({{"message", "logged out"}}, {}));
    });
}

void AuthController::refresh(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    with_repo_errors(callback, "refresh", [&] {
        const auto session = sign_in_(req).refresh(refresh_token_of(req));
        callback(with_session_cookies({{"user", session.user}}, session.tokens));
    });
}

void AuthController::me(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto principal = Security::Auth::principal_of(req);
    if (!principal) {
        callback(ErrorResponse::unauthorized("missing_principal"));
        return;
    }
    with_repo_errors(callback, "me", [&] {
        callback(Response::ok({{"user", sign_in_(req).current_user(principal->subject)}}));
    });
}

Identity::SignIn AuthController::sign_in_(const HttpRequestPtr& req) {
    const auto& config = Security::Auth::get().config();
    Identity::Ports ports;
    ports.record_session = [&config](const std::string& user_id, const std::string& jti, int ttl_sec) {
        if (!Cache::is_initialized()) {
            spdlog::warn("Cache not initialized — refresh revocation will not work");
            return true;
        }
        return Security::Sessions::record(config.cookies, user_id, jti, ttl_sec);
    };
    ports.session_is_live = [&config](const std::string& jti) {
        return Security::Sessions::is_live(config.cookies, jti);
    };
    ports.revoke_session = [&config](const std::string& jti) { Security::Sessions::revoke_jti(config.cookies, jti); };
    ports.send_confirm = [](const Domain::User& user) { Email::AccountEmails::send_confirm(user); };
    // The address and the source IP are what an investigation of credential
    // stuffing has. client_ip honours rate_limit.trust_proxy; a raw X-Real-IP
    // could be spoofed.
    ports.login_failed = [req](const std::string& user_id, const std::string& email) {
        Security::Audit::record(/*actor_id=*/"",
                                "auth.login_failed",
                                "user",
                                user_id,
                                {{"email", email}, {"ip", Security::RateLimit::client_ip(req)}});
    };
    return Identity::SignIn(users_, config, std::move(ports));
}

}  // namespace Api
