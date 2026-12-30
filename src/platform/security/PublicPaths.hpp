/**
 * @file PublicPaths.hpp
 * @brief Which routes need no session.
 * @details The platform knows only its own probes and docs. Features add theirs
 *          at startup with set_feature_paths(); those are public and, unlike the
 *          probes, rate-limited, so one declaration feeds both lists. The config
 *          keys `api.public_paths` (replaces the default) and
 *          `api.public_paths_extra` (adds to it) still apply on top.
 */

#pragma once

#include <string>

namespace Security::PublicPaths {

/// Declare the routes of every feature. Call before Auth and RateLimit start.
void set_feature_paths(const std::string& csv);

/// Probes and docs plus the feature routes.
std::string default_public_csv();

/// The feature routes alone: public, but still throttled.
std::string default_protected_csv();

}  // namespace Security::PublicPaths
