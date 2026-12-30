#include "core/admin/api/UserRequests.hpp"

namespace Api {

namespace {

std::optional<int> opt_role_id(const nlohmann::json& body) {
    if (body.contains("role_id") && body["role_id"].is_number_integer())
        return body["role_id"].get<int>();
    return std::nullopt;
}

}  // namespace

Admin::CreateUser parse_create_user(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "email");
    Validation::require(errors, body, "password");
    Validation::email(errors, body, "email");
    Validation::string_length(errors, body, "password", Validation::kPasswordMinLen, Validation::kPasswordMaxLen);
    if (errors.any())
        return {};
    return {body["email"].get<std::string>(),
            body["password"].get<std::string>(),
            Validation::opt_string(body, "first_name"),
            Validation::opt_string(body, "last_name"),
            opt_role_id(body)};
}

Admin::InviteUser parse_invite_user(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "email");
    Validation::email(errors, body, "email");
    if (errors.any())
        return {};
    return {body["email"].get<std::string>(),
            Validation::opt_string(body, "first_name"),
            Validation::opt_string(body, "last_name"),
            opt_role_id(body)};
}

Users::UserPatch parse_user_patch(const nlohmann::json& body, Validation::Errors& errors) {
    Users::UserPatch patch;
    if (body.contains("email") && body["email"].is_string()) {
        Validation::email(errors, body, "email");
        if (errors.any())
            return {};
        patch.email = body["email"].get<std::string>();
    }
    patch.role_id = opt_role_id(body);
    patch.first_name = Validation::opt_string(body, "first_name");
    patch.last_name = Validation::opt_string(body, "last_name");
    return patch;
}

}  // namespace Api
