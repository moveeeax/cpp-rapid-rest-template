/**
 * @file PgRoleStore.hpp
 * @brief RoleUnitOfWork over PostgreSQL.
 */

#pragma once

#include "core/users/data/RoleStore.hpp"

namespace Users {

class PgRoleUnitOfWork : public RoleUnitOfWork {
public:
    void read(const std::function<void(RoleStore&)>& work) override;
    void write(const std::function<void(RoleStore&)>& work) override;
};

}  // namespace Users
