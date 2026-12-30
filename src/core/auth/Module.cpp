#include "core/auth/Module.hpp"

namespace Features {

Platform::Feature auth() {
    return {.name = "auth", .public_paths = "/api/v1/auth/login,/api/v1/auth/register,/api/v1/auth/refresh"};
}

}  // namespace Features
