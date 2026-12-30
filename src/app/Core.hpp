/**
 * @file Core.hpp
 * @brief Core application module
 * @details Orchestrates initialization and shutdown of all subsystems.
 *
 * Declarations only — the bodies live in Core.cpp and app/boot/ (compiled once into
 * app_core; ADR 0003 as amended 2026-08-22): including this header no
 * longer pulls the 13 subsystem headers (database/pqxx, cache/redis++,
 * jobs, Kafka, PayPal, mailer, storage, OTel/prometheus, ...) into the
 * including TU — those includes live in the bodies. Only the binary entry
 * points and app/HealthController.hpp may include this header
 * (the module-deps gate); everyone else consults the tiny
 * core/Modules.hpp for the module switches / shutdown flag.
 */

#pragma once

#include <functional>
#include <mutex>
#include <string>
#include <vector>

#include "platform/config/Config.hpp"

namespace Core {

/**
 * @brief Surface insecure database credentials at startup.
 * @details Parses a postgresql:// URL and extracts the password component.
 *          If the password is empty or matches a known-weak default
 *          ("postgres", "password", etc.), logs a loud warn. We can't
 *          hard-fail by default because docker-compose ships
 *          postgres:postgres for the local dev stack — flip
 *          DATABASE_REQUIRE_SECURE_PASSWORD=true in any non-dev
 *          environment and the check becomes a hard error.
 *          libpq key=value-form connection strings and URLs without
 *          userinfo (peer auth, certificate auth) are skipped.
 */
void check_password_value(const std::string& password);

void check_password_safety(const std::string& url);

/**
 * @brief Initialization mode
 */
enum class InitMode {
    Full,        // API server: all subsystems
    Worker,      // Worker process: skip Tasks, skip Messaging
    MigrateOnly  // Run migrations only: Config + Observability + Database + Migrations
};

/**
 * @brief Application lifecycle manager
 */
class Application {
private:
    bool initialized = false;
    std::string config_file;
    InitMode init_mode = InitMode::Full;

public:
    void initialize(const std::string& config_path, InitMode mode = InitMode::Full);

    // Exposed so the prod-safety gate can be unit-tested without a full boot.
    static void validate_config(Config::AppConfig& cfg);

private:
    // Registers the probes the template ships with. Services that add their own
    // call Core::get().register_health_check after initialize() returns.
    void register_default_health_checks_();

public:
    using HealthFn = std::function<bool()>;

    /**
     * @brief Register a health probe. The passed callable is invoked each
     *        time /health or /ready rolls through the list.
     * @param critical When true (default) a failing probe makes /ready report
     *        NotReady (kube pulls the pod from rotation). When false the probe
     *        is "degraded": still surfaced in /health, but a failure does NOT
     *        fail readiness — for optional dependencies (SMTP, object storage,
     *        Kafka) whose outage shouldn't take the whole service out of
     *        rotation. Thread-safe; typically called once during subsystem init.
     */
    void register_health_check(std::string name, HealthFn probe, bool critical = true);

    struct ComponentHealth {
        std::string name;
        bool initialized;
        bool healthy;
        bool critical;
    };

    /**
     * @brief Report every registered probe's current state. Used by
     *        /health to produce the per-component breakdown.
     */
    std::vector<ComponentHealth> health_report();

    /**
     * @brief True iff every CRITICAL probe currently passes. Degraded
     *        (non-critical) probes are ignored — they show up in /health but
     *        never fail readiness. No `initialized` guard, so it's unit-testable
     *        directly; health_check() adds that guard for the live /ready path.
     */
    bool all_critical_healthy();

    bool health_check() { return initialized && all_critical_healthy(); }

private:
    struct HealthEntry {
        std::string name;
        HealthFn probe;
        bool critical = true;
    };
    std::vector<HealthEntry> health_checks_;
    std::mutex health_mu_;

public:
    void shutdown();

    bool is_initialized() const { return initialized; }

    void reload_config();

    // Generated from project(VERSION ...) in CMakeLists.txt — the single
    // place the version number lives (Core.cpp includes version.hpp).
    std::string version() const;
};

// ---------------------------------------------------------------------------
// Singleton
// ---------------------------------------------------------------------------
// The global Application instance (global_app) lives in Core.cpp; these
// functions are its only doorway — mirrors Jobs::'s singleton shape in
// src/platform/jobs/Jobs.cpp.

void initialize(const std::string& config_path, InitMode mode = InitMode::Full);

Application& get();

bool is_initialized();

void shutdown();

bool health_check();

// Feature-module switches (the Core::<module>_enabled() accessors) and
// the shutdown flag (Core::is_shutting_down) live in core/Modules.hpp —
// included above — so controllers can consult them without pulling in this
// composition root.

}  // namespace Core
