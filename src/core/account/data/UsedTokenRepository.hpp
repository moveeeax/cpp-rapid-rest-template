/**
 * @file UsedTokenRepository.hpp
 * @brief Single-use token nonces (used_tokens, migration 002).
 */

#pragma once

#include <string>

#include "platform/db/Database.hpp"

namespace Repositories {

class UsedTokenRepository {
public:
    /// True on the first use of @p token_hash, false on a replay.
    bool claim(const std::string& token_hash, int ttl_sec) {
        return Database::get().execute_write([&](auto& txn) {
            auto r = txn.exec_params(
                "INSERT INTO used_tokens (token_hash, expires_at) "
                "VALUES ($1, now() + make_interval(secs => $2)) "
                "ON CONFLICT (token_hash) DO NOTHING RETURNING token_hash",
                token_hash,
                ttl_sec);
            return !r.empty();
        });
    }

    void delete_expired() {
        Database::get().execute_write([&](auto& txn) {
            txn.exec("DELETE FROM used_tokens WHERE expires_at < now()");
            return 0;
        });
    }
};

}  // namespace Repositories
