#include "core/account/api/AccountRequests.hpp"

namespace Api {

std::string parse_reset_request(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "email");
    Validation::email(errors, body, "email");
    return errors.any() ? std::string{} : body["email"].get<std::string>();
}

std::string parse_new_password(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "new_password");
    Validation::string_length(errors, body, "new_password", Validation::kPasswordMinLen, Validation::kPasswordMaxLen);
    return errors.any() ? std::string{} : body["new_password"].get<std::string>();
}

EmailChange parse_email_change(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "new_email");
    Validation::email(errors, body, "new_email");
    Validation::require_string(errors, body, "password");
    if (errors.any())
        return {};
    return {body["new_email"].get<std::string>(), body["password"].get<std::string>()};
}

PasswordChange parse_password_change(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require_string(errors, body, "old_password");
    Validation::require(errors, body, "new_password");
    Validation::string_length(errors, body, "new_password", Validation::kPasswordMinLen, Validation::kPasswordMaxLen);
    if (errors.any())
        return {};
    return {body["old_password"].get<std::string>(), body["new_password"].get<std::string>()};
}

}  // namespace Api
