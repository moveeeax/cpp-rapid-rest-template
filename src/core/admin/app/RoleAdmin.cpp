#include "core/admin/app/RoleAdmin.hpp"

#include "platform/db/RepoErrors.hpp"

namespace Admin {

namespace {

// High enough that the list is never cut: roles are few.
constexpr int kListLimit = 1000;

}  // namespace

std::vector<Domain::Role> RoleAdmin::list() {
    std::vector<Domain::Role> roles;
    uow_.read([&](Users::RoleStore& store) { roles = store.list(kListLimit); });
    return roles;
}

Domain::Role RoleAdmin::create(const std::string& actor_id, const CreateRole& request) {
    Domain::Role created;
    uow_.write([&](Users::RoleStore& store) {
        created = store.create(request.name, request.permissions, request.is_default);
        store.audit({actor_id, "role.create", created.id, {{"name", created.name}}});
    });
    return created;
}

Domain::Role RoleAdmin::update(const std::string& actor_id, int id, const Users::RolePatch& patch) {
    if (patch.empty())
        throw Repositories::ValidationError("empty_patch", "Provide at least one of name / permissions / is_default");
    Domain::Role updated;
    uow_.write([&](Users::RoleStore& store) {
        updated = store.update(id, patch);
        store.audit({actor_id, "role.update", id});
    });
    return updated;
}

void RoleAdmin::remove(const std::string& actor_id, int id) {
    uow_.write([&](Users::RoleStore& store) {
        const auto existing = store.find(id);
        if (existing && existing->is_default)
            throw Repositories::ValidationError(
                "default_role_protected", "The default role cannot be deleted; promote another role to default first");
        store.remove(id);
        store.audit({actor_id, "role.delete", id});
    });
}

}  // namespace Admin
