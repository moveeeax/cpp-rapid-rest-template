/**
 * @file PublicPaths.hpp
 * @brief Auth routes reachable without a session; all of them are rate-limited.
 */

#pragma once

namespace PublicRoutes {

inline constexpr const char* kAuth = "/api/v1/auth/login,/api/v1/auth/register,/api/v1/auth/refresh";

}  // namespace PublicRoutes
