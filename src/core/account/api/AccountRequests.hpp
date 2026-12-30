/**
 * @file AccountRequests.hpp
 * @brief Request bodies of the account routes, parsed into the values the use
 *        cases take. A failed check is left in the Errors argument.
 */

#pragma once

#include <string>

#include <nlohmann/json.hpp>

#include "platform/http/Validation.hpp"

namespace Api {

struct EmailChange {
    std::string new_email;
    std::string password;
};

struct PasswordChange {
    std::string old_password;
    std::string new_password;
};

std::string parse_reset_request(const nlohmann::json& body, Validation::Errors& errors);
std::string parse_new_password(const nlohmann::json& body, Validation::Errors& errors);
EmailChange parse_email_change(const nlohmann::json& body, Validation::Errors& errors);
PasswordChange parse_password_change(const nlohmann::json& body, Validation::Errors& errors);

}  // namespace Api
