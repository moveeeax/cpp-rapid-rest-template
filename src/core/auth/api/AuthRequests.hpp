/**
 * @file AuthRequests.hpp
 * @brief Request bodies of the auth routes, parsed into the types the use cases
 *        take. A failed check is left in the Errors argument.
 */

#pragma once

#include <string>

#include <nlohmann/json.hpp>

#include "core/auth/app/SignIn.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

struct Credentials {
    std::string email;
    std::string password;
};

Identity::Registration parse_registration(const nlohmann::json& body, Validation::Errors& errors);
Credentials parse_credentials(const nlohmann::json& body, Validation::Errors& errors);

}  // namespace Api
