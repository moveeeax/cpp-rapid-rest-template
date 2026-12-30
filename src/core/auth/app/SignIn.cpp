#include "core/auth/app/SignIn.hpp"

#include <cstdint>

#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>

#include "platform/db/RepoErrors.hpp"
#include "platform/security/Jwt.hpp"
#include "platform/security/Password.hpp"
#include "platform/utils/Crypto.hpp"
#include "platform/utils/Time.hpp"

namespace Identity {

namespace {

using json = nlohmann::json;
using Repositories::NotFoundError;
using Repositories::UnauthorizedError;
using Repositories::UnavailableError;

}  // namespace

Domain::User SignIn::register_user(const Registration& r) {
    std::optional<Domain::Role> role;
    uow_.read([&](Users::UserStore& store) { role = store.default_role(); });
    if (!role) {
        spdlog::error("No default role in DB — run migrations / setup-dev");
        throw UnavailableError("misconfigured", "default role missing");
    }

    // Hashed outside the write: the write may run again, and argon2 is slow.
    const Users::NewUser user{r.email,
                              Security::Password::hash(r.password),
                              r.first_name,
                              r.last_name,
                              role->id,
                              /*confirmed=*/false};
    Domain::User created;
    uow_.write([&](Users::UserStore& store) { created = store.create(user); });
    created.role = *role;
    // A failed send does not undo the registration; the user can ask again.
    ports_.send_confirm(created);
    return created;
}

SignedIn SignIn::login(const std::string& email, const std::string& password) {
    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find_by_email(email); });

    // A missing user is checked against a dummy hash, so that both cases cost
    // one argon2 run: the response time must not tell which addresses exist.
    static const std::string kDummyHash = Security::Password::hash("timing-equalizer-not-a-real-password");
    const std::string& hash = (user && user->password_hash) ? *user->password_hash : kDummyHash;
    const bool password_ok = Security::Password::verify(password, hash);

    if (!user || !user->password_hash || !password_ok) {
        ports_.login_failed(user ? user->id : "", email);
        throw UnauthorizedError("invalid_credentials", "Invalid email or password");
    }
    auto tokens = mint_(*user);
    if (!tokens)
        throw UnavailableError("session_unavailable", "Could not mint session");
    return {std::move(*user), std::move(*tokens)};
}

void SignIn::logout(const std::string& refresh_token) {
    if (refresh_token.empty())
        return;
    std::string error;
    const auto claims = Security::Auth::verify_hs256_jwt(refresh_token, config_.jwt_secret, error);
    if (!claims)
        return;  // already invalid: nothing to revoke
    const std::string jti = claims->value("jti", "");
    if (!jti.empty())
        ports_.revoke_session(jti);
}

SignedIn SignIn::refresh(const std::string& refresh_token) {
    if (refresh_token.empty())
        throw UnauthorizedError("missing_refresh");
    std::string error;
    const auto claims = Security::Auth::verify_hs256_jwt(refresh_token, config_.jwt_secret, error);
    if (!claims)
        throw UnauthorizedError(error);
    if (claims->value("typ", "") != "refresh")
        throw UnauthorizedError("not_a_refresh");
    const std::string subject = claims->value("sub", "");
    const std::string jti = claims->value("jti", "");
    if (subject.empty() || jti.empty())
        throw UnauthorizedError("malformed_claims");
    if (!ports_.session_is_live(jti))
        throw UnauthorizedError("revoked");

    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find(subject); });
    if (!user) {
        ports_.revoke_session(jti);  // deleted while signed in
        throw UnauthorizedError("user_gone");
    }

    ports_.revoke_session(jti);
    auto tokens = mint_(*user);
    if (!tokens)
        throw UnavailableError("session_unavailable");
    return {std::move(*user), std::move(*tokens)};
}

Domain::User SignIn::current_user(const std::string& user_id) {
    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find(user_id); });
    if (!user)
        throw NotFoundError("user");
    return *user;
}

std::optional<TokenPair> SignIn::mint_(const Domain::User& user) {
    if (config_.jwt_secret.empty()) {
        spdlog::error("sign-in: JWT_SECRET unset");
        return std::nullopt;
    }
    const long now = Utils::Time::now_epoch_seconds();

    // Roles as an array even for one role, which is what the principal
    // extractor reads. The permission bits save a user lookup per request.
    json roles = json::array();
    if (user.role)
        roles.push_back(user.role->name);
    const std::uint32_t permissions = user.role ? user.role->permissions : 0u;

    json access = {
        {"sub", user.id},
        {"iat", now},
        {"exp", now + config_.cookies.access_ttl_sec},
        {"typ", "access"},
        {"confirmed", user.confirmed},
        {"permissions", permissions},
        {config_.jwt_roles_claim, roles},
    };
    if (!config_.jwt_issuer.empty())
        access["iss"] = config_.jwt_issuer;
    if (!config_.jwt_audience.empty())
        access["aud"] = config_.jwt_audience;

    const std::string jti = Utils::Crypto::random_hex(16);
    const json refresh = {
        {"sub", user.id},
        {"iat", now},
        {"exp", now + config_.cookies.refresh_ttl_sec},
        {"typ", "refresh"},
        {"jti", jti},
    };

    TokenPair pair{Security::Auth::issue_hs256_jwt(access, config_.jwt_secret),
                   Security::Auth::issue_hs256_jwt(refresh, config_.jwt_secret)};
    // A refresh token that cannot be revoked is worse than a failed login.
    if (!ports_.record_session(user.id, jti, config_.cookies.refresh_ttl_sec)) {
        spdlog::error("sign-in: failed to record refresh JTI — refusing to mint session");
        return std::nullopt;
    }
    return pair;
}

}  // namespace Identity
