/**
 * @file UserAdmin.hpp
 * @brief What an administrator can do with users. No HTTP and no SQL here.
 * @details Errors are the types with_repo_errors() already maps: ValidationError
 *          is a 400, NotFoundError a 404, ConflictError a 409. Every change is
 *          audited in the same transaction.
 */

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "core/users/data/UserStore.hpp"

namespace Admin {

struct UserPage {
    std::vector<Domain::User> users;
    long total{0};
};

struct CreateUser {
    std::string email;
    std::string password;
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;
    std::optional<int> role_id;  // the default role when empty
};

struct InviteUser {
    std::string email;
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;
    std::optional<int> role_id;
};

class UserAdmin {
public:
    using SendInvite = std::function<void(const Domain::User&)>;

    explicit UserAdmin(Users::UserUnitOfWork& uow) : uow_(uow) {}

    UserPage list(int limit, int offset);
    Domain::User get(const std::string& id);
    Domain::User create(const std::string& actor_id, const CreateUser& request);
    /// @p send runs after the user is committed.
    Domain::User invite(const std::string& actor_id, const InviteUser& request, const SendInvite& send);
    Domain::User update(const std::string& actor_id, const std::string& id, const Users::UserPatch& patch);
    void remove(const std::string& actor_id, const std::string& id);

private:
    Domain::User add_(const std::string& actor_id,
                      const char* action,
                      Users::NewUser user,
                      std::optional<int> role_id,
                      const char* invalid_role_message);

    Users::UserUnitOfWork& uow_;
};

}  // namespace Admin
