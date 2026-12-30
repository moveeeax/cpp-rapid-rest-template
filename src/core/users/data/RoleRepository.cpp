#include "core/users/data/RoleRepository.hpp"

#include "platform/db/Database.hpp"

namespace Repositories {

std::optional<Domain::Role> RoleRepository::find_by_name(const std::string& name) {
    return Database::get().execute_read([&](auto& txn) -> std::optional<Domain::Role> {
        auto r =
            txn.exec_params("SELECT id, name, permissions, is_default, created_at FROM roles WHERE name = $1", name);
        if (r.empty())
            return std::nullopt;
        return Domain::Role::from_row(r[0]);
    });
}

std::optional<Domain::Role> RoleRepository::find_default() {
    return Database::get().execute_read([&](auto& txn) -> std::optional<Domain::Role> {
        auto r = txn.exec(
            "SELECT id, name, permissions, is_default, created_at "
            "FROM roles WHERE is_default = TRUE LIMIT 1");
        if (r.empty())
            return std::nullopt;
        return Domain::Role::from_row(r[0]);
    });
}

}  // namespace Repositories
