/**
 * @file FeatureSwitch.hpp
 * @brief Which switched-off feature, if any, owns a request path.
 */

#pragma once

#include <string>
#include <vector>

#include "platform/module/Feature.hpp"

namespace Api::middleware {

/// The name of the feature whose routes cover @p path and whose switch is off,
/// or nullptr. Matching ignores case, as Drogon's router does.
const char* disabled_feature(const std::vector<Platform::Feature>& features, const std::string& path);

/// Names of the features whose switch is off, in the order given.
std::vector<std::string> disabled_features(const std::vector<Platform::Feature>& features);

}  // namespace Api::middleware
