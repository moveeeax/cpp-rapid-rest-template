#include "core/account/Module.hpp"

namespace Features {

Platform::Feature account() {
    return {.name = "account",
            // Email-link routes: whoever clicks them has no session.
            .public_paths =
                "/api/v1/account/confirm/*,/api/v1/account/reset-password-request,"
                "/api/v1/account/reset-password/*,/api/v1/account/change-email/*,"
                "/api/v1/account/join-from-invite/*"};
}

}  // namespace Features
