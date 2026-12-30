/**
 * @file RoleAdmin.hpp
 * @brief What an administrator can do with roles. No HTTP and no SQL here.
 * @details Errors are the types with_repo_errors() maps. Every change is
 *          audited in the same transaction.
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "core/users/data/RoleStore.hpp"

namespace Admin {

struct CreateRole {
    std::string name;
    std::uint32_t permissions{0};
    bool is_default{false};
};

class RoleAdmin {
public:
    explicit RoleAdmin(Users::RoleUnitOfWork& uow) : uow_(uow) {}

    std::vector<Domain::Role> list();
    Domain::Role create(const std::string& actor_id, const CreateRole& request);
    Domain::Role update(const std::string& actor_id, int id, const Users::RolePatch& patch);
    /// The default role stays: new accounts need one.
    void remove(const std::string& actor_id, int id);

private:
    Users::RoleUnitOfWork& uow_;
};

}  // namespace Admin
