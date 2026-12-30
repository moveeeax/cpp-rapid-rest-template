/**
 * @file test_user_admin.cpp
 * @brief The admin user use cases against an in-memory store: no database.
 */

#include <map>

#include <gtest/gtest.h>

#include "core/admin/app/UserAdmin.hpp"
#include "platform/db/RepoErrors.hpp"

namespace {

class FakeStore : public Users::UserStore, public Users::UserUnitOfWork {
public:
    std::map<std::string, Domain::User> users;
    std::vector<Users::AuditNote> notes;

    void read(const std::function<void(Users::UserStore&)>& work) override { work(*this); }
    void write(const std::function<void(Users::UserStore&)>& work) override { work(*this); }

    std::optional<Domain::Role> role(int id) override {
        if (id != 1)
            return std::nullopt;
        Domain::Role r;
        r.id = 1;
        r.name = "User";
        return r;
    }
    std::optional<Domain::Role> default_role() override { return role(1); }
    std::optional<Domain::User> find(const std::string& id) override {
        const auto it = users.find(id);
        return it == users.end() ? std::nullopt : std::optional<Domain::User>(it->second);
    }
    std::vector<Domain::User> list(int, int) override { return {}; }
    long count() override { return static_cast<long>(users.size()); }
    Domain::User create(const Users::NewUser& n) override {
        Domain::User u;
        u.id = "new";
        u.email = n.email;
        u.role_id = n.role_id;
        u.confirmed = n.confirmed;
        users[u.id] = u;
        return u;
    }
    void update(const std::string& id, const Users::UserPatch& p) override {
        if (p.email)
            users.at(id).email = *p.email;
    }
    void remove(const std::string& id) override { users.erase(id); }
    void audit(const Users::AuditNote& note) override { notes.push_back(note); }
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

TEST(UserAdmin, AnAdminCannotChangeTheirOwnRole) {
    FakeStore store;
    Users::UserPatch patch;
    patch.role_id = 1;
    EXPECT_EQ(error_code([&] { Admin::UserAdmin(store).update("me", "me", patch); }), "self_role_change");
    EXPECT_TRUE(store.notes.empty());
}

TEST(UserAdmin, AnAdminCannotDeleteThemselves) {
    FakeStore store;
    EXPECT_EQ(error_code([&] { Admin::UserAdmin(store).remove("me", "me"); }), "self_delete");
}

TEST(UserAdmin, AnUnknownRoleIsRefused) {
    FakeStore store;
    const Admin::InviteUser request{"a@example.com", std::nullopt, std::nullopt, 7};
    EXPECT_EQ(error_code([&] { Admin::UserAdmin(store).invite("me", request, [](const Domain::User&) {}); }),
              "invalid_role");
    EXPECT_TRUE(store.users.empty());
}

TEST(UserAdmin, AnInviteIsUnconfirmedAuditedAndSent) {
    FakeStore store;
    std::string sent_to;
    const Admin::InviteUser request{"a@example.com", std::nullopt, std::nullopt, std::nullopt};
    const auto user = Admin::UserAdmin(store).invite("me", request, [&](const Domain::User& u) { sent_to = u.email; });
    EXPECT_FALSE(user.confirmed);
    EXPECT_EQ(sent_to, "a@example.com");
    ASSERT_EQ(store.notes.size(), 1u);
    EXPECT_EQ(store.notes[0].action, "user.invite");
}

TEST(UserAdmin, UpdatingAMissingUserIsNotFound) {
    FakeStore store;
    EXPECT_THROW(Admin::UserAdmin(store).update("me", "gone", {}), Repositories::NotFoundError);
    EXPECT_TRUE(store.notes.empty());
}

}  // namespace
