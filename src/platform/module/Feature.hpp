/**
 * @file Feature.hpp
 * @brief What a feature tells the application about itself. Each core part and
 *        each module returns one from its Module.hpp; app/Features.cpp lists them.
 *        HTTP controllers are listed in app/Api.hpp: the worker links features
 *        and must not link routes.
 */

#pragma once

namespace Jobs {
class Dispatcher;
}

namespace Platform {

struct Feature {
    const char* name;
    /// Comma-separated routes that need no session; they are rate-limited.
    const char* public_paths = "";
    /// Comma-separated routes served only while enabled() is true; the rest of
    /// the time they answer 404 (platform/http/FeatureSwitch). Same syntax as
    /// public_paths: exact, or a prefix ending in *.
    const char* routes = "";
    /// The module's master switch. nullptr: the feature is always on.
    bool (*enabled)() = nullptr;
    /// Runs once at startup, after the mailer. Throws to refuse to boot.
    void (*initialize)() = nullptr;
    /// Adds the job types the worker runs for this feature.
    void (*register_jobs)(Jobs::Dispatcher&) = nullptr;
    /// Adds periodic tasks. Server only: the worker runs no Tasks.
    void (*schedule)() = nullptr;
};

}  // namespace Platform
