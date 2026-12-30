#include "core/account/app/SelfService.hpp"

#include <exception>
#include <optional>

#include <spdlog/spdlog.h>

#include "platform/db/RepoErrors.hpp"
#include "platform/security/Password.hpp"
#include "platform/security/Tokens.hpp"
#include "platform/utils/Crypto.hpp"

namespace Account {

namespace {

using Repositories::ConflictError;
using Repositories::NotFoundError;
using Repositories::UnauthorizedError;
using Repositories::ValidationError;
using Security::Tokens::Purpose;

// How long a used token is remembered: at least as long as the token lives.
constexpr int kConfirmTtlSec = 7 * 24 * 3600;
constexpr int kResetTtlSec = 3600;
constexpr int kChangeEmailTtlSec = 3600;

Security::Tokens::VerifyResult verified(const std::string& secret,
                                        const std::string& token,
                                        Purpose purpose,
                                        const char* invalid_message) {
    auto result = Security::Tokens::verify(secret, token, purpose);
    if (!result.ok)
        throw ValidationError("invalid_token", invalid_message);
    return result;
}

}  // namespace

bool SelfService::resend_confirmation(const std::string& user_id) {
    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find(user_id); });
    if (!user)
        throw NotFoundError("user");
    if (user->confirmed)
        return false;
    ports_.send_confirm(*user);
    return true;
}

void SelfService::confirm(const std::string& token) {
    const auto claims = verified(secret_, token, Purpose::Confirm, "Confirmation link is invalid or has expired");
    // One use only: a captured link must not stay replayable for its whole life.
    if (!claim_(token, kConfirmTtlSec))
        throw ValidationError("invalid_token", "Confirmation link has already been used");
    bool found = false;
    uow_.write([&](Users::UserStore& store) { found = store.mark_confirmed(claims.sub); });
    if (!found)
        throw NotFoundError("user");
}

void SelfService::request_password_reset(const std::string& email) {
    try {
        std::optional<Domain::User> user;
        uow_.read([&](Users::UserStore& store) { user = store.find_by_email(email); });
        if (user) {
            ports_.send_reset(*user);
        } else {
            // No address in the log: it would be a second way to enumerate accounts.
            spdlog::debug("[reset-request] no matching user — silent ack");
        }
    } catch (const std::exception& e) {
        // Reporting a failure would reveal that the lookup ran.
        spdlog::error("requestReset failed: {}", e.what());
    }
}

void SelfService::reset_password(const std::string& token, const std::string& new_password) {
    const auto claims = verified(secret_, token, Purpose::ResetPassword, "Reset link is invalid or has expired");
    if (!claim_(token, kResetTtlSec))
        throw ValidationError("invalid_token", "Reset link has already been used");
    const std::string hash = Security::Password::hash(new_password);
    uow_.write([&](Users::UserStore& store) { store.set_password_hash(claims.sub, hash); });
    // Whoever holds an old refresh token, the attacker included, is locked out.
    ports_.revoke_sessions(claims.sub);
}

void SelfService::request_email_change(const std::string& user_id,
                                       const std::string& password,
                                       const std::string& new_email) {
    const auto user = with_password_(user_id, password, "Wrong password");
    ports_.send_change_email(user, new_email);
}

void SelfService::change_email(const std::string& token) {
    const auto claims = verified(secret_, token, Purpose::ChangeEmail, "Change-email link is invalid or has expired");
    const auto it = claims.extra.find("new_email");
    if (it == claims.extra.end() || !it->is_string())
        throw ValidationError("invalid_token", "Token is missing the new email");
    const std::string new_email = it->get<std::string>();

    // Checked before the token is claimed, so that a taken address does not burn
    // the link. The unique index still covers the race up to the write.
    std::optional<Domain::User> taken;
    uow_.read([&](Users::UserStore& store) { taken = store.find_by_email(new_email); });
    if (taken && taken->id != claims.sub)
        throw ConflictError("email_taken", "That email address is already in use");
    if (!claim_(token, kChangeEmailTtlSec))
        throw ValidationError("invalid_token", "Change-email link has already been used");

    Users::UserPatch patch;
    patch.email = new_email;
    uow_.write([&](Users::UserStore& store) { store.update(claims.sub, patch); });
}

void SelfService::accept_invite(const std::string& token, const std::string& new_password) {
    const auto claims = verified(secret_, token, Purpose::Invite, "Invitation link is invalid or has expired");
    const std::string hash = Security::Password::hash(new_password);
    // The store only redeems a pending invite, so no claim is needed here, and a
    // failed write does not burn the link.
    bool redeemed = false;
    uow_.write([&](Users::UserStore& store) { redeemed = store.redeem_invite(claims.sub, hash); });
    if (!redeemed)
        throw ValidationError("invalid_token", "This invitation has already been used or is no longer valid");
    ports_.revoke_sessions(claims.sub);
}

void SelfService::change_password(const std::string& user_id,
                                  const std::string& old_password,
                                  const std::string& new_password) {
    const auto user = with_password_(user_id, old_password, "Original password is incorrect");
    const std::string hash = Security::Password::hash(new_password);
    uow_.write([&](Users::UserStore& store) { store.set_password_hash(user.id, hash); });
    ports_.revoke_sessions(user.id);
}

Domain::User SelfService::with_password_(const std::string& user_id,
                                         const std::string& password,
                                         const char* wrong_password_message) {
    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find(user_id); });
    if (!user || !user->password_hash)
        throw UnauthorizedError("invalid_credentials");
    if (!Security::Password::verify(password, *user->password_hash))
        throw UnauthorizedError("invalid_credentials", wrong_password_message);
    return *user;
}

bool SelfService::claim_(const std::string& token, int ttl_sec) {
    try {
        return ports_.claim_token(Utils::Crypto::sha256_hex(token), ttl_sec);
    } catch (const std::exception& e) {
        spdlog::warn("token claim failed ({}) — refusing token", e.what());
        return false;
    }
}

}  // namespace Account
