#include "core/auth/api/AuthRequests.hpp"

namespace Api {

Identity::Registration parse_registration(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "email");
    Validation::require(errors, body, "password");
    Validation::email(errors, body, "email");
    Validation::string_length(errors, body, "password", Validation::kPasswordMinLen, Validation::kPasswordMaxLen);
    if (errors.any())
        return {};
    return {body["email"].get<std::string>(),
            body["password"].get<std::string>(),
            Validation::opt_string(body, "first_name"),
            Validation::opt_string(body, "last_name")};
}

Credentials parse_credentials(const nlohmann::json& body, Validation::Errors& errors) {
    // require_string, not require: {"password": 123} must be a 400, not a 500.
    Validation::require_string(errors, body, "email");
    Validation::require_string(errors, body, "password");
    if (errors.any())
        return {};
    return {body["email"].get<std::string>(), body["password"].get<std::string>()};
}

}  // namespace Api
