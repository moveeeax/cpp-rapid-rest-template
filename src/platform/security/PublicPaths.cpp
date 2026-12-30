#include "platform/security/PublicPaths.hpp"

#include "platform/utils/Strings.hpp"

namespace Security::PublicPaths {

namespace {
std::string& feature_paths() {
    static std::string paths;
    return paths;
}
}  // namespace

void set_feature_paths(const std::string& csv) {
    feature_paths() = csv;
}

std::string default_public_csv() {
    const std::string infra = Utils::Strings::kInfraPublicPathsCsv;
    return feature_paths().empty() ? infra : infra + "," + feature_paths();
}

std::string default_protected_csv() {
    return feature_paths();
}

}  // namespace Security::PublicPaths
