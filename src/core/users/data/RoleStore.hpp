/**
 * @file RoleStore.hpp
 * @brief What a role use case needs from storage, as an interface. Same shape
 *        as UserStore.
 */

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "core/users/domain/Role.hpp"

namespace Users {

/// Empty members keep their current value.
struct RolePatch {
    std::optional<std::string> name;
    std::optional<std::uint32_t> permissions;
    std::optional<bool> is_default;

    bool empty() const { return !name && !permissions && !is_default; }
};

struct RoleAuditNote {
    std::string actor_id;
    std::string action;
    int role_id{0};
    nlohmann::json details = nlohmann::json::object();
};

/// The operations available inside one transaction.
class RoleStore {
public:
    virtual ~RoleStore() = default;

    virtual std::vector<Domain::Role> list(int limit) = 0;
    virtual std::optional<Domain::Role> find(int id) = 0;
    virtual Domain::Role create(const std::string& name, std::uint32_t permissions, bool is_default) = 0;
    virtual Domain::Role update(int id, const RolePatch& patch) = 0;
    virtual void remove(int id) = 0;
    virtual void audit(const RoleAuditNote& note) = 0;
};

/// Same contract as UserUnitOfWork.
class RoleUnitOfWork {
public:
    virtual ~RoleUnitOfWork() = default;
    virtual void read(const std::function<void(RoleStore&)>& work) = 0;
    virtual void write(const std::function<void(RoleStore&)>& work) = 0;
};

}  // namespace Users
