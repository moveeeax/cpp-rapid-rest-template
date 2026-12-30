/**
 * @file PublicPaths.hpp
 * @brief The anonymous reading surface: posts, the sitemap and served uploads.
 */

#pragma once

namespace PublicRoutes {

inline constexpr const char* kContent =
    "/api/v1/public/posts,/api/v1/public/posts/*,"
    "/posts/*,/sitemap.xml,/uploads/*";

}  // namespace PublicRoutes
