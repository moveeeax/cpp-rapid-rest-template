/**
 * @file UserStore.hpp
 * @brief What a user use case needs from storage, as an interface: the use
 *        cases run against PostgreSQL in production and a fake in unit tests.
 */

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "core/users/domain/Role.hpp"
#include "core/users/domain/User.hpp"

namespace Users {

struct NewUser {
    std::string email;
    std::optional<std::string> password_hash;  // empty for an invite
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;
    int role_id{0};
    bool confirmed{false};
};

/// Empty members keep their current value.
struct UserPatch {
    std::optional<std::string> email;
    std::optional<int> role_id;
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;

    bool empty() const { return !email && !role_id && !first_name && !last_name; }
};

struct AuditNote {
    std::string actor_id;
    std::string action;
    std::string user_id;
    nlohmann::json details = nlohmann::json::object();
};

/// The operations available inside one transaction.
class UserStore {
public:
    virtual ~UserStore() = default;

    virtual std::optional<Domain::Role> role(int id) = 0;
    virtual std::optional<Domain::Role> default_role() = 0;
    virtual std::optional<Domain::User> find(const std::string& id) = 0;
    virtual std::optional<Domain::User> find_by_email(const std::string& email) = 0;
    virtual std::vector<Domain::User> list(int limit, int offset) = 0;
    virtual long count() = 0;
    virtual Domain::User create(const NewUser& user) = 0;
    virtual void update(const std::string& id, const UserPatch& patch) = 0;
    virtual void remove(const std::string& id) = 0;
    /// False when there is no such user.
    virtual bool mark_confirmed(const std::string& id) = 0;
    virtual void set_password_hash(const std::string& id, const std::string& hash) = 0;
    /// Sets the first password of a pending invite and confirms it. False when
    /// the user is not a pending invite, so a link cannot reset a live account.
    virtual bool redeem_invite(const std::string& id, const std::string& password_hash) = 0;
    virtual void audit(const AuditNote& note) = 0;
};

/**
 * @brief Runs work against a UserStore. write() commits everything or nothing
 *        and may run @p work again after a transient failure, so the work must
 *        have no effects outside the store.
 */
class UserUnitOfWork {
public:
    virtual ~UserUnitOfWork() = default;
    virtual void read(const std::function<void(UserStore&)>& work) = 0;
    virtual void write(const std::function<void(UserStore&)>& work) = 0;
};

}  // namespace Users
