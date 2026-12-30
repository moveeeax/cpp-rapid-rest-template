/**
 * @file Core.cpp
 * @brief The order things start and stop in. What each step does lives in
 *        app/boot/.
 */

#include "app/Core.hpp"

#include <memory>
#include <stdexcept>

#include <spdlog/spdlog.h>

#include "app/Features.hpp"
#include "app/boot/Metrics.hpp"
#include "app/boot/Subsystems.hpp"
#include "platform/cache/Cache.hpp"
#include "platform/db/Database.hpp"
#include "platform/db/Migrations.hpp"
#include "platform/jobs/Jobs.hpp"
#include "platform/mail/Mailer.hpp"
#include "platform/messaging/Messaging.hpp"
#include "platform/observability/Observability.hpp"
#include "platform/security/Auth.hpp"
#include "platform/security/Idempotency.hpp"
#include "platform/security/RateLimit.hpp"
#include "platform/storage/Storage.hpp"
#include "platform/tasks/Tasks.hpp"
#include "platform/utils/Retry.hpp"
#include "version.hpp"

namespace Core {

void Application::initialize(const std::string& config_path, InitMode mode) {
    if (initialized) {
        throw std::runtime_error("Application already initialized");
    }
    config_file = config_path;
    init_mode = mode;

    try {
        Config::initialize(config_file);
        auto& cfg = Config::get();

        Boot::init_observability(cfg);
        spdlog::info("=== Application Initialization Started ===");

        validate_config(cfg);

        Boot::init_database(cfg);
        Boot::init_migrations(cfg, mode);
        if (mode == InitMode::MigrateOnly) {
            initialized = true;
            spdlog::info("=== Migrations completed (MigrateOnly mode) ===");
            return;
        }

        Boot::init_cache(cfg);
        Storage::initialize(cfg);
        if (mode != InitMode::Worker) {
            Boot::init_messaging(cfg);
            Tasks::initialize();
            Boot::register_database_metrics(cfg);
            for (const auto& feature : Features::all()) {
                if (feature.schedule)
                    feature.schedule();
            }
        }
        Boot::init_security();
        Boot::init_jobs(cfg);
        // Mailer comes up after Jobs because the typical flow is
        // Jobs::submit("email", payload) → worker → Mailer::send.
        // It's also useful in synchronous paths during dev.
        Email::initialize();
        // Features come after the mailer: their startup may send mail.
        for (const auto& feature : Features::all()) {
            if (feature.initialize)
                feature.initialize();
        }
        register_default_health_checks_();

        initialized = true;
        spdlog::info("=== Application Initialization Complete ===");
    } catch (const std::exception& e) {
        spdlog::error("Application initialization failed: {}", e.what());
        shutdown();
        throw;
    }
}

void Application::shutdown() {
    // No early return on !initialized: initialize() calls shutdown() from
    // its catch block to unwind a PARTIAL init (e.g. Cache threw while
    // Database/Observability/Config were already up). Each module's
    // shutdown() is a no-op when its global is null, so running them all
    // unconditionally is safe and leaves nothing dangling for a retry.
    spdlog::info("=== Application Shutdown Started ===");

    if (Email::is_initialized())
        Email::shutdown();
    if (Jobs::is_initialized())
        Jobs::shutdown();
    if (Security::Idempotency::is_initialized())
        Security::Idempotency::shutdown();
    if (Security::RateLimit::is_initialized())
        Security::RateLimit::shutdown();
    if (Security::Auth::is_initialized())
        Security::Auth::shutdown();
    if (Tasks::is_initialized())
        Tasks::shutdown();
    if (Messaging::is_initialized())
        Messaging::shutdown();
    if (Cache::is_initialized())
        Cache::shutdown();
    if (Migrations::is_initialized())
        Migrations::shutdown();
    if (Database::is_initialized())
        Database::shutdown();

    if (Observability::is_initialized()) {
        spdlog::info("=== Application Shutdown Complete ===");
        // Unbind metric sinks before tearing down the registry they
        // point at — events after this would otherwise dereference a
        // freed Prometheus family.
        Retry::reset_metrics();
        Database::reset_query_metrics();
        Observability::shutdown();
    }

    if (Config::is_initialized())
        Config::shutdown();

    initialized = false;
}

void Application::reload_config() {
    if (!initialized) {
        throw std::runtime_error("Cannot reload config: application not initialized");
    }
    spdlog::info("Reloading configuration from: {}", config_file);
    Config::get().reload();
    spdlog::info("Configuration reloaded successfully");
}

std::string Application::version() const {
    return CPP_API_VERSION;
}

// ---------------------------------------------------------------------------
// Singleton
// ---------------------------------------------------------------------------

namespace {

/// The global application instance — file-local, reachable only through the
/// free functions below (global_jobs / global_paypal_client pattern).
std::unique_ptr<Application> global_app = nullptr;

}  // namespace

void initialize(const std::string& config_path, InitMode mode) {
    if (global_app != nullptr) {
        throw std::runtime_error("Application already initialized");
    }
    global_app = std::make_unique<Application>();
    try {
        global_app->initialize(config_path, mode);
    } catch (...) {
        // Leave no dangling global on failure so the next call can try again.
        global_app.reset();
        throw;
    }
}

Application& get() {
    if (global_app == nullptr) {
        throw std::runtime_error("Application not initialized");
    }
    return *global_app;
}

bool is_initialized() {
    return global_app != nullptr && global_app->is_initialized();
}

void shutdown() {
    if (global_app) {
        global_app->shutdown();
        global_app.reset();
    }
}

bool health_check() {
    if (!is_initialized())
        return false;
    return global_app->health_check();
}

}  // namespace Core
