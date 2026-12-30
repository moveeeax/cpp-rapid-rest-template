/**
 * @file Enabled.hpp
 * @brief The content module's master switch (CONTENT_ENABLED, off by default).
 * @details Module.cpp hands it to Platform::Feature: routes are statically
 *          registered and answer 404 while it is false. Config::get() throws
 *          when uninitialized (tests around Core teardown): that counts as off.
 */

#pragma once

#include "platform/config/Config.hpp"

namespace Core {

inline bool content_enabled() {
    if (!Config::is_initialized())
        return false;
    return Config::get().get<bool>("content.enabled", "CONTENT_ENABLED", false);
}

}  // namespace Core
