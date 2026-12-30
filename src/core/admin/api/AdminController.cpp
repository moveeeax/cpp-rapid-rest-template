/**
 * @file AdminController.cpp
 * @brief Bodies for src/core/admin/api/AdminController.hpp — compiled once into
 *        app_core. The route list, self-protection rules and helper
 *        contracts are documented on the declarations in the header.
 */

#include "core/admin/api/AdminController.hpp"

#include <cstdint>

#include <nlohmann/json.hpp>

#include "core/admin/api/UserRequests.hpp"
#include "core/users/data/RoleRepository.hpp"
#include "core/users/emails/AccountEmails.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/RequestUtils.hpp"
#include "platform/http/Validation.hpp"
#include "platform/security/Audit.hpp"
#include "platform/security/Auth.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

void AdminController::listUsers(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_ADMIN(req, callback);
    const auto page = parse_page_params(req, /*default_limit=*/50, /*max_limit=*/200);

    with_repo_errors(callback, "admin listUsers", [&] {
        const auto result = Admin::UserAdmin(users_).list(page.limit, page.offset);
        callback(Response::paginated(to_json_array(result.users), result.total, page.limit, page.offset));
    });
}

void AdminController::createUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto request = parse_create_user(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "admin createUser", [&] {
        const auto created = Admin::UserAdmin(users_).create(actor_of(req), request);
        callback(Response::created({{"data", json(created)}}));
    });
}

void AdminController::inviteUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto request = parse_invite_user(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "admin inviteUser", [&] {
        const auto created = Admin::UserAdmin(users_).invite(
            actor_of(req), request, [](const Domain::User& user) { Email::AccountEmails::send_invite(user); });
        callback(Response::created({{"data", json(created)}, {"message", "Invitation sent"}}));
    });
}

void AdminController::getUser(const HttpRequestPtr& req,
                              std::function<void(const HttpResponsePtr&)>&& callback,
                              const std::string& id) {
    API_REQUIRE_ADMIN(req, callback);
    if (!require_user_id(id, callback))
        return;
    with_repo_errors(callback, "admin getUser", [&] {
        const auto user = Admin::UserAdmin(users_).get(id);
        callback(Response::ok({{"data", user}}));
    });
}

void AdminController::updateUser(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id) {
    API_REQUIRE_ADMIN(req, callback);
    if (!require_user_id(id, callback))
        return;
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto patch = parse_user_patch(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "admin updateUser", [&] {
        const auto user = Admin::UserAdmin(users_).update(actor_of(req), id, patch);
        callback(Response::ok({{"data", user}}));
    });
}

void AdminController::deleteUser(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id) {
    API_REQUIRE_ADMIN(req, callback);
    if (!require_user_id(id, callback))
        return;
    with_repo_errors(callback, "admin deleteUser", [&] {
        Admin::UserAdmin(users_).remove(actor_of(req), id);
        callback(Response::ok({{"message", "User deleted"}}));
    });
}

void AdminController::listRoles(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_ADMIN(req, callback);
    with_repo_errors(callback, "admin listRoles", [&] {
        Repositories::RoleRepository repo;
        // CrudBase::list defaults to LIMIT 100; roles are few but pass a
        // high cap so the list isn't silently truncated (was unbounded
        // before the CrudBase refactor).
        auto roles = repo.list(1000);
        callback(Response::list(to_json_array(roles)));
    });
}

void AdminController::createRole(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    Validation::require(errs, body, "name");
    Validation::string_length(errs, body, "name", 1, 64);
    if (!body.contains("permissions") || !body["permissions"].is_number_integer()) {
        errs.add("permissions", "invalid_type", "must be an integer bitmask");
    }
    Validation::boolean(errs, body, "is_default");
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    const auto perms = static_cast<std::uint32_t>(body["permissions"].get<long>());
    // Explicit null passes Validation::boolean (absent == null == "default"),
    // but body.value(k, false) would throw type_error.302 on it.
    const bool has_is_default = body.contains("is_default") && body["is_default"].is_boolean();
    const bool is_default = has_is_default && body["is_default"].get<bool>();
    with_repo_errors(callback, "admin createRole", [&] {
        Repositories::RoleRepository repo;
        auto created = repo.create(body["name"].get<std::string>(), perms, is_default);
        Security::Audit::record(
            actor_of(req), "role.create", "role", std::to_string(created.id), {{"name", created.name}});
        callback(Response::created({{"data", json(created)}}));
    });
}

void AdminController::updateRole(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id_str) {
    API_REQUIRE_ADMIN(req, callback);
    const auto role_id = require_role_id(id_str, callback);
    if (!role_id)
        return;
    const int id = *role_id;
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    std::optional<std::string> name;
    std::optional<std::uint32_t> permissions;
    std::optional<bool> is_default;
    if (body.contains("name") && body["name"].is_string())
        name = body["name"].get<std::string>();
    if (body.contains("permissions") && body["permissions"].is_number_integer())
        permissions = static_cast<std::uint32_t>(body["permissions"].get<long>());
    if (body.contains("is_default") && body["is_default"].is_boolean())
        is_default = body["is_default"].get<bool>();
    if (!name && !permissions && !is_default) {
        callback(ErrorResponse::bad_request("empty_patch", "Provide at least one of name / permissions / is_default"));
        return;
    }
    with_repo_errors(callback, "admin updateRole", [&] {
        Repositories::RoleRepository repo;
        auto updated = repo.update(id, name, permissions, is_default);
        Security::Audit::record(actor_of(req), "role.update", "role", std::to_string(id));
        callback(Response::ok({{"data", json(updated)}}));
    });
}

void AdminController::deleteRole(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id_str) {
    API_REQUIRE_ADMIN(req, callback);
    const auto role_id = require_role_id(id_str, callback);
    if (!role_id)
        return;
    const int id = *role_id;
    with_repo_errors(callback, "admin deleteRole", [&] {
        Repositories::RoleRepository repo;
        // Self-protection: refuse to delete the default role —
        // future sign-ups would have nowhere to land.
        auto existing = repo.find(id);
        if (existing && existing->is_default) {
            callback(ErrorResponse::bad_request(
                "default_role_protected", "The default role cannot be deleted; promote another role to default first"));
            return;
        }
        repo.remove(id);
        Security::Audit::record(actor_of(req), "role.delete", "role", std::to_string(id));
        callback(Response::ok({{"message", "Role deleted"}}));
    });
}

std::string AdminController::actor_of(const HttpRequestPtr& req) {
    auto p = Security::Auth::principal_of(req);
    return p ? p->subject : std::string{};
}

bool AdminController::require_user_id(const std::string& id,
                                      const std::function<void(const HttpResponsePtr&)>& callback) {
    if (is_valid_uuid(id))
        return true;
    callback(ErrorResponse::bad_request("invalid_id", "Malformed user id"));
    return false;
}

std::optional<int> AdminController::require_role_id(const std::string& id_str,
                                                    const std::function<void(const HttpResponsePtr&)>& callback) {
    const int id = parse_int(id_str, -1);
    if (id <= 0) {
        callback(ErrorResponse::bad_request("invalid_id"));
        return std::nullopt;
    }
    return id;
}

}  // namespace Api
