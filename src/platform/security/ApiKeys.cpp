#include "platform/security/ApiKeys.hpp"

#include <spdlog/spdlog.h>

#include "platform/db/Database.hpp"
#include "platform/utils/Crypto.hpp"

namespace Security::ApiKeys {

GeneratedKey generate() {
    GeneratedKey g;
    g.plaintext = std::string(kPrefix) + Utils::Crypto::random_hex(32);  // 256-bit secret
    g.key_hash = Utils::Crypto::sha256_hex(g.plaintext);
    g.prefix = g.plaintext.substr(0, 12);  // e.g. "cpk_a1b2c3d4"
    return g;
}

std::string extract_key(const drogon::HttpRequestPtr& req) {
    const std::string& x = req->getHeader("X-API-Key");
    if (!x.empty())
        return x;
    const std::string& authz_header = req->getHeader("Authorization");
    const std::string_view authz{authz_header};
    constexpr std::string_view key_prefix{kPrefix};
    for (const std::string_view scheme : {std::string_view{"Bearer "}, std::string_view{"ApiKey "}}) {
        if (authz.size() > scheme.size() && authz.starts_with(scheme)) {
            const std::string_view tok = authz.substr(scheme.size());
            if (tok.starts_with(key_prefix))
                return std::string(tok);
        }
    }
    return "";
}

bool request_has_key(const drogon::HttpRequestPtr& req) {
    return !extract_key(req).empty();
}

std::optional<Security::Auth::AuthPrincipal> authenticate(const drogon::HttpRequestPtr& req) {
    const std::string key = extract_key(req);
    if (key.empty())
        return std::nullopt;
    const std::string key_hash = Utils::Crypto::sha256_hex(key);

    try {
        return Database::get().execute_write([&](auto& txn) -> std::optional<Security::Auth::AuthPrincipal> {
            auto r = txn.exec_params(
                "WITH authed AS ("
                "  SELECT k.id, k.user_id, r.permissions "
                "  FROM api_keys k "
                "  JOIN users u ON u.id = k.user_id "
                "  JOIN roles r ON r.id = u.role_id "
                "  WHERE k.key_hash = $1 AND k.revoked_at IS NULL "
                "), bumped AS ("
                "  UPDATE api_keys SET last_used_at = now() "
                "  WHERE id = (SELECT id FROM authed) "
                "    AND (last_used_at IS NULL OR last_used_at < now() - make_interval(secs => $2)) "
                ") "
                "SELECT user_id, permissions FROM authed",
                key_hash,
                kLastUsedThrottleSecs);
            if (r.empty())
                return std::nullopt;
            const auto user_id = r[0]["user_id"].template as<std::string>();
            const auto permissions = r[0]["permissions"].template as<long long>();
            Security::Auth::AuthPrincipal p;
            p.subject = user_id;
            p.raw_claims = json{{"sub", user_id}, {"permissions", permissions}};
            return p;
        });
    } catch (const std::exception& e) {
        spdlog::warn("api-key auth: lookup failed ({})", e.what());
        return std::nullopt;
    }
}

}  // namespace Security::ApiKeys
