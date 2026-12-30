/**
 * @file ApiKeys.hpp
 * @brief Authenticate machine clients by API key / personal access token.
 *
 * A key is `cpk_<64 hex>` — high entropy, so we store only its SHA-256 hash
 * (a fast hash is fine; unlike passwords there's nothing to brute-force). The
 * request layer hashes the presented key and looks it up. The plaintext is
 * returned to the user exactly once, at creation (see ApiKeyController).
 */

#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <drogon/HttpRequest.h>

#include <nlohmann/json.hpp>

#include "platform/security/Auth.hpp"

namespace Security::ApiKeys {

using json = nlohmann::json;

/// Distinguishes an API key from a JWT in the Authorization header.
inline constexpr const char* kPrefix = "cpk_";

struct GeneratedKey {
    std::string plaintext;  // shown to the user ONCE — never stored
    std::string key_hash;   // sha256_hex(plaintext) — what the DB stores
    std::string prefix;     // first chars, for later display
};

/// Mint a new key. The caller stores key_hash + prefix and returns plaintext once.
GeneratedKey generate();

/// Pull a `cpk_`-prefixed credential from the request: the X-API-Key header, or
/// an `Authorization: Bearer <key>` / `ApiKey <key>` whose token has the prefix.
/// Returns "" when none is present (so the caller falls through to JWT/cookie).
std::string extract_key(const drogon::HttpRequestPtr& req);

bool request_has_key(const drogon::HttpRequestPtr& req);

/**
 * @brief Authenticate the request's API key. Returns a principal carrying the
 *        owning user's subject + role permissions, or nullopt if the key is
 *        absent / unknown / revoked.
 *
 * Runs on PRIMARY (a just-issued key must authenticate immediately — no replica
 * lag). last_used_at is stamped THROTTLED: a single CTE always returns the auth
 * row but only UPDATEs the timestamp when it is older than kLastUsedThrottleSecs,
 * so a high-QPS key costs a read + a no-op update (0 rows, no WAL) on the common
 * path instead of an indexed-row write per request.
 */
inline constexpr int kLastUsedThrottleSecs = 60;

std::optional<Security::Auth::AuthPrincipal> authenticate(const drogon::HttpRequestPtr& req);

}  // namespace Security::ApiKeys
