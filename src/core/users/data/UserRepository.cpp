#include "core/users/data/UserRepository.hpp"

#include "platform/db/Database.hpp"

namespace Repositories {

std::optional<Domain::User> UserRepository::find(const std::string& id, bool from_primary) {
    return find_by_("u.id", id, from_primary);
}

std::optional<Domain::User> UserRepository::find_by_email(const std::string& email) {
    return find_by_("u.email", email);
}

std::optional<Domain::User> UserRepository::find_by_(const char* col, const std::string& value, bool from_primary) {
    auto query = [&](auto& txn) { return find_in(txn, col, value); };
    return from_primary ? Database::get().execute_read_primary(query) : Database::get().execute_read(query);
}

std::vector<Domain::User> UserRepository::list(int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(
            std::string(kSelectWithRole) + "ORDER BY u.created_at DESC LIMIT $1 OFFSET $2", limit, offset);
        std::vector<Domain::User> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(user_with_role_from_row(row));
        return out;
    });
}

Domain::User UserRepository::create(const std::string& email,
                                    const std::optional<std::string>& password_hash,
                                    const std::optional<std::string>& first_name,
                                    const std::optional<std::string>& last_name,
                                    int role_id,
                                    bool confirmed) {
    return Database::get().execute_write(
        [&](auto& txn) { return create_in(txn, email, password_hash, first_name, last_name, role_id, confirmed); });
}

void UserRepository::update_password_hash(const std::string& id, const std::string& new_hash) {
    Database::get().execute_write([&](auto& txn) {
        set_password_hash_in(txn, id, new_hash);
        return 0;
    });
}

void UserRepository::change_role(const std::string& id, int new_role_id) {
    Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params("UPDATE users SET role_id = $1 WHERE id = $2 RETURNING id", new_role_id, id);
        if (r.empty())
            throw UserNotFound{};
        return 0;
    });
}

void UserRepository::remove(const std::string& id) {
    Database::get().execute_write([&](auto& txn) {
        remove_in(txn, id);
        return 0;
    });
}

long UserRepository::count() {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec("SELECT COUNT(*) FROM users");
        return r[0][0].template as<long>();
    });
}

}  // namespace Repositories
