/**
 * @file AuthController.hpp
 * @brief Auth endpoints: register, login, logout, refresh, me.
 *
 * flask-base parity: app/account/views.py login() / register() / logout().
 * Differences from flask-base:
 *   - Returns JSON, not HTML. The frontend handles redirects.
 *   - Cookie-based session (HttpOnly + SameSite=Lax) instead of Flask-Login.
 *   - Refresh-token rotation: every /refresh returns a brand-new refresh JWT
 *     and invalidates the previous JTI in Redis. Logout deletes the JTI.
 *   - Email-confirmation token generation lives here so /register can fire
 *     it; the actual SMTP send is wired in stage 2 (AccountController +
 *     Mailer). Until then we log the link at INFO level.
 *
 * Declarations only — the handler bodies live in AuthController.cpp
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

#include "core/auth/app/SignIn.hpp"
#include "core/users/data/PgUserStore.hpp"

namespace Api {

using namespace drogon;
using json = nlohmann::json;

class AuthController : public HttpController<AuthController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AuthController::registerUser, "/api/v1/auth/register", Post);
    ADD_METHOD_TO(AuthController::login, "/api/v1/auth/login", Post);
    ADD_METHOD_TO(AuthController::logout, "/api/v1/auth/logout", Post);
    ADD_METHOD_TO(AuthController::refresh, "/api/v1/auth/refresh", Post);
    ADD_METHOD_TO(AuthController::me, "/api/v1/auth/me", Get);
    METHOD_LIST_END

    // ---------------------------------------------------------------------
    // POST /api/auth/register
    //
    // Body: { email, password, first_name?, last_name? }
    // Behaviour: creates an unconfirmed user, generates a confirm-email
    // token, and (stage 2) emails it. NOT auto-login — flask-base parity:
    // user has to click the link, then log in.
    // ---------------------------------------------------------------------
    void registerUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/auth/login
    //
    // Body: { email, password }
    // Returns: { user } + Set-Cookie access/refresh.
    // Generic 401 on either wrong email or wrong password (no user
    // enumeration). flask-base does the same thing with one flash message.
    // ---------------------------------------------------------------------
    void login(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/auth/logout
    //
    // Reads refresh-token cookie, deletes its JTI from Redis (so further
    // /refresh calls fail), and zeroes both cookies.
    // ---------------------------------------------------------------------
    void logout(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // POST /api/auth/refresh
    //
    // Reads refresh-token cookie, verifies it, checks the JTI is still
    // live in Redis, rotates: new access + new refresh (with new JTI),
    // deletes the old JTI. Returns the user payload.
    // ---------------------------------------------------------------------
    void refresh(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    // ---------------------------------------------------------------------
    // GET /api/auth/me
    //
    // Returns the authenticated user. Requires a valid access token (the
    // global auth middleware already gates the path). 401 if missing /
    // expired; 404 if the user row vanished mid-session.
    // ---------------------------------------------------------------------
    void me(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

private:
    /// The use cases wired to PostgreSQL, Redis and the mail queue.
    Identity::SignIn sign_in_(const HttpRequestPtr& req);

    Users::PgUserUnitOfWork users_;
};

}  // namespace Api
