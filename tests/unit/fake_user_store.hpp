/**
 * @file fake_user_store.hpp
 * @brief In-memory Users::UserStore for use-case tests: one default role (id 1),
 *        no transactions.
 */

#pragma once

#include <map>
#include <string>
#include <vector>

#include "core/users/data/UserStore.hpp"

namespace TestFakes {

class FakeUserStore : public Users::UserStore, public Users::UserUnitOfWork {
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
    std::optional<Domain::User> find_by_email(const std::string& email) override {
        for (const auto& [id, user] : users)
            if (user.email == email)
                return user;
        return std::nullopt;
    }
    std::vector<Domain::User> list(int, int) override { return {}; }
    long count() override { return static_cast<long>(users.size()); }
    Domain::User create(const Users::NewUser& n) override {
        Domain::User u;
        u.id = "new";
        u.email = n.email;
        u.password_hash = n.password_hash;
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
    bool mark_confirmed(const std::string& id) override {
        if (!users.count(id))
            return false;
        users.at(id).confirmed = true;
        return true;
    }
    void set_password_hash(const std::string& id, const std::string& hash) override {
        users.at(id).password_hash = hash;
    }
    bool redeem_invite(const std::string& id, const std::string& password_hash) override {
        const auto it = users.find(id);
        if (it == users.end() || it->second.confirmed || it->second.password_hash)
            return false;
        it->second.password_hash = password_hash;
        it->second.confirmed = true;
        return true;
    }
    void audit(const Users::AuditNote& note) override { notes.push_back(note); }
};

}  // namespace TestFakes
