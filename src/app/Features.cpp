#include "app/Features.hpp"

#include "core/account/Module.hpp"
#include "core/auth/Module.hpp"
#include "core/users/Module.hpp"
#include "modules/billing/Module.hpp"
#include "modules/content/Module.hpp"

namespace Features {

const std::vector<Platform::Feature>& all() {
    static const std::vector<Platform::Feature> features = {
        users(),
        auth(),
        account(),
        content(),
        billing(),
    };
    return features;
}

}  // namespace Features
