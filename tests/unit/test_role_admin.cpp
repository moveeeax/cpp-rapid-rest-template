/**
 * @file test_role_admin.cpp
 * @brief The admin role use cases against an in-memory store: no database.
 */

#include <map>

#include <gtest/gtest.h>

#include "core/admin/app/RoleAdmin.hpp"
#include "platform/db/RepoErrors.hpp"

namespace {

class FakeRoles : public Users::RoleStore, public Users::RoleUnitOfWork {
public:
    std::map<int, Domain::Role> roles;
    std::vector<Users::RoleAuditNote> notes;

    void read(const std::function<void(Users::RoleStore&)>& work) override { work(*this); }
    void write(const std::function<void(Users::RoleStore&)>& work) override { work(*this); }

    std::vector<Domain::Role> list(int) override { return {}; }
    std::optional<Domain::Role> find(int id) override {
        const auto it = roles.find(id);
        return it == roles.end() ? std::nullopt : std::optional<Domain::Role>(it->second);
    }
    Domain::Role create(const std::string& name, std::uint32_t permissions, bool is_default) override {
        Domain::Role r;
        r.id = 2;
        r.name = name;
        r.permissions = permissions;
        r.is_default = is_default;
        roles[r.id] = r;
        return r;
    }
    Domain::Role update(int id, const Users::RolePatch&) override { return roles.at(id); }
    void remove(int id) override { roles.erase(id); }
    void audit(const Users::RoleAuditNote& note) override { notes.push_back(note); }
};

template <typename Fn>
std::string error_code(Fn&& fn) {
    try {
        fn();
    } catch (const Repositories::ValidationError& e) {
        return e.code();
    }
    return "";
}

TEST(RoleAdmin, TheDefaultRoleCannotBeDeleted) {
    FakeRoles store;
    store.roles[1].is_default = true;
    EXPECT_EQ(error_code([&] { Admin::RoleAdmin(store).remove("me", 1); }), "default_role_protected");
    EXPECT_EQ(store.roles.size(), 1U);
    EXPECT_TRUE(store.notes.empty());
}

TEST(RoleAdmin, AnEmptyPatchIsRefused) {
    FakeRoles store;
    EXPECT_EQ(error_code([&] { Admin::RoleAdmin(store).update("me", 1, {}); }), "empty_patch");
    EXPECT_TRUE(store.notes.empty());
}

TEST(RoleAdmin, EveryChangeIsAudited) {
    FakeRoles store;
    Admin::RoleAdmin admin(store);
    const auto created = admin.create("me", {"Editor", 1, false});
    admin.remove("me", created.id);
    ASSERT_EQ(store.notes.size(), 2U);
    EXPECT_EQ(store.notes[0].action, "role.create");
    EXPECT_EQ(store.notes[1].action, "role.delete");
}

}  // namespace
