/**
 * @file RoleRepository.hpp
 * @brief All SQL touching `roles` lives here.
 *
 * flask-base parity: app/models/user.py — Role queries via SQLAlchemy.
 */

#pragma once

#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <vector>

#include "core/users/domain/Role.hpp"
#include "platform/db/CrudBase.hpp"
#include "platform/db/Database.hpp"
#include "platform/db/RepoErrors.hpp"
#include "platform/db/SqlErrors.hpp"

namespace Repositories {

// Stable 409 codes / 404 resource carried on the exception, so with_repo_errors()
// maps them without including this header.
struct DuplicateRole : ConflictError {
    DuplicateRole() : ConflictError("role_exists", "A role with that name already exists") {}
};

struct RoleNotFound : NotFoundError {
    RoleNotFound() : NotFoundError("role") {}
};

struct RoleInUse : ConflictError {
    RoleInUse() : ConflictError("role_in_use", "Reassign users away from this role before deleting") {}
};

class RoleRepository : public CrudBase<RoleRepository, Domain::Role, int> {
public:
    // CrudBase contract — supplies find(id) / list(limit,offset) / count().
    static constexpr const char* kTable = "roles";
    static constexpr const char* kColumns = "id, name, permissions, is_default, created_at";
    static constexpr const char* kIdColumn = "id";
    static constexpr const char* kOrderBy = "id";

    std::optional<Domain::Role> find_by_name(const std::string& name);

    /**
     * @brief Default role for new sign-ups. Migration 001 marks "User" as
     *        the default; this query is idempotent if the seed didn't run.
     */
    std::optional<Domain::Role> find_default();

    /// A new default role takes the flag from the old one.
    template <typename Txn>
    static Domain::Role create_in(Txn& txn, const std::string& name, std::uint32_t permissions, bool is_default) {
        return detail::translate_sql(
            [&] {
                if (is_default)
                    txn.exec("UPDATE roles SET is_default = FALSE WHERE is_default = TRUE");
                auto r = txn.exec_params(
                    "INSERT INTO roles (name, permissions, is_default) VALUES ($1, $2, $3) "
                    "RETURNING id, name, permissions, is_default, created_at",
                    name,
                    static_cast<int>(permissions),
                    is_default);
                return Domain::Role::from_row(r[0]);
            },
            detail::throw_on<DuplicateRole>("23505"));
    }

    template <typename Txn>
    static Domain::Role update_in(Txn& txn,
                                  int id,
                                  const std::optional<std::string>& name,
                                  std::optional<std::uint32_t> permissions,
                                  std::optional<bool> is_default) {
        return detail::translate_sql(
            [&] {
                if (is_default && *is_default) {
                    txn.exec_params("UPDATE roles SET is_default = FALSE WHERE id <> $1 AND is_default = TRUE", id);
                }
                auto r = txn.exec_params(
                    "UPDATE roles SET "
                    "  name        = COALESCE($1, name), "
                    "  permissions = COALESCE($2, permissions), "
                    "  is_default  = COALESCE($3, is_default) "
                    "WHERE id = $4 "
                    "RETURNING id, name, permissions, is_default, created_at",
                    name,
                    permissions ? std::optional<int>(static_cast<int>(*permissions)) : std::nullopt,
                    is_default,
                    id);
                if (r.empty())
                    throw RoleNotFound{};
                return Domain::Role::from_row(r[0]);
            },
            detail::throw_on<DuplicateRole>("23505"));
    }

    template <typename Txn>
    static void remove_in(Txn& txn, int id) {
        detail::translate_sql(
            [&] {
                auto r = txn.exec_params("DELETE FROM roles WHERE id = $1 RETURNING id", id);
                if (r.empty())
                    throw RoleNotFound{};
                return 0;
            },
            detail::throw_on<RoleInUse>("23503"));
    }
};

}  // namespace Repositories
