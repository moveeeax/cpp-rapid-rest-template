/**
 * @file Enabled.hpp
 * @brief The content module's master switch (CONTENT_ENABLED, off by default).
 * @details Routes are statically registered, so handlers consult this per
 *          request and answer 404 while the module is off. Config::get() throws
 *          when uninitialized (tests around Core teardown): that counts as off.
 */

#pragma once

#include <functional>

#include <drogon/HttpResponse.h>

#include "platform/config/Config.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Core {

inline bool content_enabled() {
    if (!Config::is_initialized())
        return false;
    return Config::get().get<bool>("content.enabled", "CONTENT_ENABLED", false);
}

}  // namespace Core

namespace Api {

/// Gate a content handler: with the module off the whole surface answers 404
/// instead of a 500 against a missing table. Returns false after responding:
/// `if (!require_content_enabled(callback)) return;`.
inline bool require_content_enabled(const std::function<void(const drogon::HttpResponsePtr&)>& callback) {
    if (Core::content_enabled())
        return true;
    callback(ErrorResponse::not_found("content"));
    return false;
}

}  // namespace Api
