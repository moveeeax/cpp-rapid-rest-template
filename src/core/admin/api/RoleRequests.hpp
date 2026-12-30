/**
 * @file RoleRequests.hpp
 * @brief Request bodies of the admin role routes.
 */

#pragma once

#include <nlohmann/json.hpp>

#include "core/admin/app/RoleAdmin.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

Admin::CreateRole parse_create_role(const nlohmann::json& body, Validation::Errors& errors);
/// Members of the wrong type are ignored; an empty patch is refused by the use case.
Users::RolePatch parse_role_patch(const nlohmann::json& body);

}  // namespace Api
