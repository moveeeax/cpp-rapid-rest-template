#include "core/users/data/PgUserStore.hpp"

#include "core/users/data/UserRepository.hpp"
#include "platform/db/Database.hpp"
#include "platform/security/Audit.hpp"

namespace Users {

namespace {

using Repositories::UserRepository;

template <typename Txn>
class PgUserStore : public UserStore {
public:
    explicit PgUserStore(Txn& txn) : txn_(txn) {}

    std::optional<Domain::Role> role(int id) override { return role_where_("WHERE id = $1", id); }
    std::optional<Domain::Role> default_role() override { return role_where_("WHERE is_default = $1 LIMIT 1", true); }
    std::optional<Domain::User> find(const std::string& id) override {
        return UserRepository::find_in(txn_, "u.id", id);
    }
    std::optional<Domain::User> find_by_email(const std::string& email) override {
        return UserRepository::find_in(txn_, "u.email", email);
    }
    std::vector<Domain::User> list(int limit, int offset) override {
        auto rows = txn_.exec_params(
            std::string(UserRepository::kSelectWithRole) + "ORDER BY u.created_at DESC LIMIT $1 OFFSET $2",
            limit,
            offset);
        std::vector<Domain::User> out;
        out.reserve(rows.size());
        for (const auto& row : rows)
            out.push_back(UserRepository::user_with_role_from_row(row));
        return out;
    }
    long count() override { return txn_.exec("SELECT COUNT(*) FROM users").at(0).at(0).template as<long>(); }
    Domain::User create(const NewUser& u) override {
        return UserRepository::create_in(
            txn_, u.email, u.password_hash, u.first_name, u.last_name, u.role_id, u.confirmed);
    }
    void update(const std::string& id, const UserPatch& p) override {
        UserRepository::update_in(txn_, id, p.email, p.role_id, p.first_name, p.last_name);
    }
    void remove(const std::string& id) override { UserRepository::remove_in(txn_, id); }
    bool mark_confirmed(const std::string& id) override { return UserRepository::mark_confirmed_in(txn_, id); }
    void set_password_hash(const std::string& id, const std::string& hash) override {
        UserRepository::set_password_hash_in(txn_, id, hash);
    }
    bool redeem_invite(const std::string& id, const std::string& password_hash) override {
        return UserRepository::redeem_invite_in(txn_, id, password_hash);
    }
    void audit(const AuditNote& n) override {
        Security::Audit::record_in(txn_, n.actor_id, n.action, "user", n.user_id, n.details);
    }

private:
    template <typename Value>
    std::optional<Domain::Role> role_where_(const char* where, Value value) {
        auto r = txn_.exec_params(
            std::string("SELECT id, name, permissions, is_default, created_at FROM roles ") + where, value);
        if (r.empty())
            return std::nullopt;
        return Domain::Role::from_row(r[0]);
    }

    Txn& txn_;
};

}  // namespace

void PgUserUnitOfWork::read(const std::function<void(UserStore&)>& work) {
    Database::get().execute_read([&](auto& txn) {
        PgUserStore store(txn);
        work(store);
        return 0;
    });
}

void PgUserUnitOfWork::write(const std::function<void(UserStore&)>& work) {
    Database::get().execute_write([&](auto& txn) {
        PgUserStore store(txn);
        work(store);
        return 0;
    });
}

}  // namespace Users
