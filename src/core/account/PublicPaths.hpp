/**
 * @file PublicPaths.hpp
 * @brief Email-link routes: whoever clicks them has no session.
 */

#pragma once

namespace PublicRoutes {

inline constexpr const char* kAccount =
    "/api/v1/account/confirm/*,/api/v1/account/reset-password-request,"
    "/api/v1/account/reset-password/*,/api/v1/account/change-email/*,"
    "/api/v1/account/join-from-invite/*";

}  // namespace PublicRoutes
