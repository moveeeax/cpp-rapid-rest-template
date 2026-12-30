#include "core/admin/api/RoleRequests.hpp"

#include <cstdint>
#include <string>

namespace Api {

Admin::CreateRole parse_create_role(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "name");
    Validation::string_length(errors, body, "name", 1, 64);
    if (!body.contains("permissions") || !body["permissions"].is_number_integer())
        errors.add("permissions", "invalid_type", "must be an integer bitmask");
    Validation::boolean(errors, body, "is_default");
    if (errors.any())
        return {};
    // Explicit null passes Validation::boolean, but body.value() would throw on it.
    return {body["name"].get<std::string>(),
            static_cast<std::uint32_t>(body["permissions"].get<long>()),
            body.contains("is_default") && body["is_default"].is_boolean() && body["is_default"].get<bool>()};
}

Users::RolePatch parse_role_patch(const nlohmann::json& body) {
    Users::RolePatch patch;
    if (body.contains("name") && body["name"].is_string())
        patch.name = body["name"].get<std::string>();
    if (body.contains("permissions") && body["permissions"].is_number_integer())
        patch.permissions = static_cast<std::uint32_t>(body["permissions"].get<long>());
    if (body.contains("is_default") && body["is_default"].is_boolean())
        patch.is_default = body["is_default"].get<bool>();
    return patch;
}

}  // namespace Api
