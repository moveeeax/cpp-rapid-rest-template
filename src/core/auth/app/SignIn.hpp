/**
 * @file SignIn.hpp
 * @brief Registration and sessions: register, log in, rotate and drop the token
 *        pair, read the current user. No HTTP and no SQL here; failures are the
 *        error types with_repo_errors() maps.
 */

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "core/users/data/UserStore.hpp"
#include "platform/security/Auth.hpp"

namespace Identity {

/// Effects outside the user store.
struct Ports {
    /// False when the session cannot be recorded, and so could never be revoked.
    std::function<bool(const std::string& user_id, const std::string& jti, int ttl_sec)> record_session;
    std::function<bool(const std::string& jti)> session_is_live;
    std::function<void(const std::string& jti)> revoke_session;
    std::function<void(const Domain::User&)> send_confirm;
    /// @p user_id is empty when no account has that address.
    std::function<void(const std::string& user_id, const std::string& email)> login_failed;
};

struct Registration {
    std::string email;
    std::string password;
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;
};

struct TokenPair {
    std::string access;
    std::string refresh;
};

struct SignedIn {
    Domain::User user;
    TokenPair tokens;
};

class SignIn {
public:
    SignIn(Users::UserUnitOfWork& uow, const Security::Auth::AuthConfig& config, Ports ports)
        : uow_(uow), config_(config), ports_(std::move(ports)) {}

    /// Creates an unconfirmed user. Does not sign them in.
    Domain::User register_user(const Registration& request);
    /// One error for an unknown address and for a wrong password.
    SignedIn login(const std::string& email, const std::string& password);
    void logout(const std::string& refresh_token);
    /// Replaces the pair; the old refresh token stops working.
    SignedIn refresh(const std::string& refresh_token);
    Domain::User current_user(const std::string& user_id);

private:
    /// Empty when no pair can be issued.
    std::optional<TokenPair> mint_(const Domain::User& user);

    Users::UserUnitOfWork& uow_;
    const Security::Auth::AuthConfig& config_;
    Ports ports_;
};

}  // namespace Identity
