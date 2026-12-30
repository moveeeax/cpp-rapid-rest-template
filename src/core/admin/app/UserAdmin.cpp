#include "core/admin/app/UserAdmin.hpp"

#include "platform/db/RepoErrors.hpp"
#include "platform/security/Password.hpp"

namespace Admin {

using Repositories::NotFoundError;
using Repositories::ValidationError;

UserPage UserAdmin::list(int limit, int offset) {
    UserPage page;
    uow_.read([&](Users::UserStore& store) {
        page.users = store.list(limit, offset);
        page.total = store.count();
    });
    return page;
}

Domain::User UserAdmin::get(const std::string& id) {
    std::optional<Domain::User> user;
    uow_.read([&](Users::UserStore& store) { user = store.find(id); });
    if (!user)
        throw NotFoundError("user");
    return *user;
}

Domain::User UserAdmin::create(const std::string& actor_id, const CreateUser& r) {
    // Admin-created users are confirmed already: no email round trip.
    Users::NewUser user{r.email, Security::Password::hash(r.password), r.first_name, r.last_name, 0, true};
    return add_(actor_id, "user.create", std::move(user), r.role_id, "Role does not exist");
}

Domain::User UserAdmin::invite(const std::string& actor_id, const InviteUser& r, const SendInvite& send) {
    // No password yet: they set one through the invite link.
    Users::NewUser user{r.email, std::nullopt, r.first_name, r.last_name, 0, false};
    auto created = add_(actor_id, "user.invite", std::move(user), r.role_id, "");
    send(created);
    return created;
}

Domain::User UserAdmin::add_(const std::string& actor_id,
                             const char* action,
                             Users::NewUser user,
                             std::optional<int> role_id,
                             const char* invalid_role_message) {
    Domain::User created;
    uow_.write([&](Users::UserStore& store) {
        const auto role = role_id ? store.role(*role_id) : store.default_role();
        if (!role)
            throw ValidationError("invalid_role", invalid_role_message);
        user.role_id = role->id;
        created = store.create(user);
        created.role = *role;
        store.audit({actor_id, action, created.id, {{"email", created.email}}});
    });
    return created;
}

Domain::User UserAdmin::update(const std::string& actor_id, const std::string& id, const Users::UserPatch& patch) {
    // Otherwise the last admin can lock everyone out by accident.
    if (patch.role_id && actor_id == id)
        throw ValidationError("self_role_change", "You cannot change the role of your own account; ask another admin");
    std::optional<Domain::User> fresh;
    uow_.write([&](Users::UserStore& store) {
        if (patch.role_id && !store.role(*patch.role_id))
            throw ValidationError("invalid_role", "");
        if (!patch.empty())
            store.update(id, patch);
        fresh = store.find(id);
        if (!fresh)
            throw NotFoundError("user");
        store.audit({actor_id, "user.update", id});
    });
    return *fresh;
}

void UserAdmin::remove(const std::string& actor_id, const std::string& id) {
    if (actor_id == id)
        throw ValidationError("self_delete", "You cannot delete your own account; ask another admin");
    uow_.write([&](Users::UserStore& store) {
        store.remove(id);
        store.audit({actor_id, "user.delete", id});
    });
}

}  // namespace Admin
