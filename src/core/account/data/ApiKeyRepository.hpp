/**
 * @file ApiKeyRepository.hpp
 * @brief Owner-scoped access to the api_keys table (migration 005). The hot
 *        auth-by-hash lookup lives in platform/security/ApiKeys.hpp; this repository is
 *        the management surface (create / list / revoke), always scoped to the
 *        owning user so one user can never see or revoke another's keys.
 */

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/account/domain/ApiKey.hpp"

namespace Repositories {

class ApiKeyRepository {
public:
    // Metadata columns only — key_hash is write-only from here.
    static constexpr const char* kColumns = "id, user_id, name, prefix, last_used_at, revoked_at, created_at";

    Domain::ApiKey create(const std::string& user_id,
                          const std::string& name,
                          const std::string& key_hash,
                          const std::string& prefix);

    std::vector<Domain::ApiKey> list_for_user(const std::string& user_id);

    /// Soft-revoke a key the caller owns. Returns false if it doesn't exist, is
    /// already revoked, or belongs to someone else (no IDOR, no info leak).
    bool revoke(const std::string& id, const std::string& user_id);
};

}  // namespace Repositories
