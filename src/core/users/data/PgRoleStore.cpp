#include "core/users/data/PgRoleStore.hpp"

#include <string>

#include "core/users/data/RoleRepository.hpp"
#include "platform/db/Database.hpp"
#include "platform/security/Audit.hpp"

namespace Users {

namespace {

using Repositories::RoleRepository;

template <typename Txn>
class PgRoleStore : public RoleStore {
public:
    explicit PgRoleStore(Txn& txn) : txn_(txn) {}

    std::vector<Domain::Role> list(int limit) override {
        auto rows = txn_.exec_params(
            std::string("SELECT ") + RoleRepository::kColumns + " FROM roles ORDER BY id LIMIT $1", limit);
        std::vector<Domain::Role> out;
        out.reserve(rows.size());
        for (const auto& row : rows)
            out.push_back(Domain::Role::from_row(row));
        return out;
    }
    std::optional<Domain::Role> find(int id) override {
        auto r = txn_.exec_params(std::string("SELECT ") + RoleRepository::kColumns + " FROM roles WHERE id = $1", id);
        if (r.empty())
            return std::nullopt;
        return Domain::Role::from_row(r[0]);
    }
    Domain::Role create(const std::string& name, std::uint32_t permissions, bool is_default) override {
        return RoleRepository::create_in(txn_, name, permissions, is_default);
    }
    Domain::Role update(int id, const RolePatch& patch) override {
        return RoleRepository::update_in(txn_, id, patch.name, patch.permissions, patch.is_default);
    }
    void remove(int id) override { RoleRepository::remove_in(txn_, id); }
    void audit(const RoleAuditNote& n) override {
        Security::Audit::record_in(txn_, n.actor_id, n.action, "role", std::to_string(n.role_id), n.details);
    }

private:
    Txn& txn_;
};

}  // namespace

void PgRoleUnitOfWork::read(const std::function<void(RoleStore&)>& work) {
    Database::get().execute_read([&](auto& txn) {
        PgRoleStore store(txn);
        work(store);
        return 0;
    });
}

void PgRoleUnitOfWork::write(const std::function<void(RoleStore&)>& work) {
    Database::get().execute_write([&](auto& txn) {
        PgRoleStore store(txn);
        work(store);
        return 0;
    });
}

}  // namespace Users
