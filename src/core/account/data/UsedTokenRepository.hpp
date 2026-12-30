/**
 * @file UsedTokenRepository.hpp
 * @brief Single-use token nonces (used_tokens, migration 002).
 */

#pragma once

#include <string>

namespace Repositories {

class UsedTokenRepository {
public:
    /// True on the first use of @p token_hash, false on a replay.
    bool claim(const std::string& token_hash, int ttl_sec);

    void delete_expired();
};

}  // namespace Repositories
