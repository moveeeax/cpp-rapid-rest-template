/**
 * @file UserRequests.hpp
 * @brief Request bodies of the admin user routes, parsed into the types the use
 *        cases take. A failed check is left in the Errors argument.
 */

#pragma once

#include <nlohmann/json.hpp>

#include "core/admin/app/UserAdmin.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

Admin::CreateUser parse_create_user(const nlohmann::json& body, Validation::Errors& errors);
Admin::InviteUser parse_invite_user(const nlohmann::json& body, Validation::Errors& errors);
Users::UserPatch parse_user_patch(const nlohmann::json& body, Validation::Errors& errors);

}  // namespace Api
