#include "core/account/data/ApiKeyRepository.hpp"

#include "platform/db/Database.hpp"

namespace Repositories {

Domain::ApiKey ApiKeyRepository::create(const std::string& user_id,
                                        const std::string& name,
                                        const std::string& key_hash,
                                        const std::string& prefix) {
    return Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params(
            std::string("INSERT INTO api_keys (user_id, name, key_hash, prefix) VALUES ($1, $2, $3, $4) "
                        "RETURNING ") +
                kColumns,
            user_id,
            name,
            key_hash,
            prefix);
        return Domain::ApiKey::from_row(r[0]);
    });
}

std::vector<Domain::ApiKey> ApiKeyRepository::list_for_user(const std::string& user_id) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(
            std::string("SELECT ") + kColumns + " FROM api_keys WHERE user_id = $1 ORDER BY created_at DESC", user_id);
        std::vector<Domain::ApiKey> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(Domain::ApiKey::from_row(row));
        return out;
    });
}

bool ApiKeyRepository::revoke(const std::string& id, const std::string& user_id) {
    return Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params(
            "UPDATE api_keys SET revoked_at = now() "
            "WHERE id = $1 AND user_id = $2 AND revoked_at IS NULL RETURNING id",
            id,
            user_id);
        return !r.empty();
    });
}

}  // namespace Repositories
