/**
 * @file Enabled.hpp
 * @brief The billing module's master switch (BILLING_ENABLED, off by default).
 * @details Routes are statically registered, so handlers consult this per
 *          request and answer 404 while the module is off. Config::get() throws
 *          when uninitialized (tests around Core teardown): that counts as off.
 */

#pragma once

#include "platform/config/Config.hpp"

namespace Core {

inline bool billing_enabled() {
    if (!Config::is_initialized())
        return false;
    return Config::get().get<bool>("billing.enabled", "BILLING_ENABLED", false);
}

}  // namespace Core
