#include "platform/http/FeatureSwitch.hpp"

#include <algorithm>
#include <cctype>

#include "platform/utils/Strings.hpp"

namespace Api::middleware {

const char* disabled_feature(const std::vector<Platform::Feature>& features, const std::string& path) {
    std::string lowered = path;
    std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char c) { return std::tolower(c); });
    for (const auto& feature : features) {
        if (!feature.enabled)
            continue;
        const auto routes = Utils::Strings::merge_csv_sets(feature.routes, "");
        if (Utils::Strings::path_is_public(routes, lowered) && !feature.enabled())
            return feature.name;
    }
    return nullptr;
}

std::vector<std::string> disabled_features(const std::vector<Platform::Feature>& features) {
    std::vector<std::string> names;
    for (const auto& feature : features) {
        if (feature.enabled && !feature.enabled())
            names.emplace_back(feature.name);
    }
    return names;
}

}  // namespace Api::middleware
