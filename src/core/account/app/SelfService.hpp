/**
 * @file SelfService.hpp
 * @brief What users can do with their own account: confirm and change the
 *        e-mail address, set, reset and change the password. No HTTP and no SQL
 *        here; failures are the error types with_repo_errors() maps.
 */

#pragma once

#include <functional>
#include <string>
#include <utility>

#include "core/users/data/UserStore.hpp"

namespace Account {

/// Effects outside the user store.
struct Ports {
    /// True on the first use of a token hash, false on a replay.
    std::function<bool(const std::string& token_hash, int ttl_sec)> claim_token;
    std::function<void(const std::string& user_id)> revoke_sessions;
    std::function<void(const Domain::User&)> send_confirm;
    std::function<void(const Domain::User&)> send_reset;
    std::function<void(const Domain::User&, const std::string& new_email)> send_change_email;
};

class SelfService {
public:
    SelfService(Users::UserUnitOfWork& uow, Ports ports, std::string token_secret)
        : uow_(uow), ports_(std::move(ports)), secret_(std::move(token_secret)) {}

    /// False when the address is already confirmed and nothing was sent.
    bool resend_confirmation(const std::string& user_id);
    void confirm(const std::string& token);
    /// Never fails: the answer must not tell whether the address is registered.
    void request_password_reset(const std::string& email);
    /// Signs the user out everywhere.
    void reset_password(const std::string& token, const std::string& new_password);
    /// The confirmation goes to @p new_email, not to the current address.
    void request_email_change(const std::string& user_id, const std::string& password, const std::string& new_email);
    void change_email(const std::string& token);
    void accept_invite(const std::string& token, const std::string& new_password);
    /// Signs the user out everywhere.
    void change_password(const std::string& user_id, const std::string& old_password, const std::string& new_password);

private:
    Domain::User with_password_(const std::string& user_id,
                                const std::string& password,
                                const char* wrong_password_message);
    /// Fails closed: a token that cannot be recorded counts as used.
    bool claim_(const std::string& token, int ttl_sec);

    Users::UserUnitOfWork& uow_;
    Ports ports_;
    std::string secret_;
};

}  // namespace Account
