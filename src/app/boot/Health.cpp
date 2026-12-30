/**
 * @file Health.cpp
 * @brief The health probe registry and the probes the template ships with.
 */

#include <string>
#include <utility>

#include <spdlog/spdlog.h>

#include "app/Core.hpp"
#include "platform/cache/Cache.hpp"
#include "platform/db/Database.hpp"
#include "platform/jobs/Jobs.hpp"

namespace Core {

void Application::register_default_health_checks_() {
    if (Database::is_initialized()) {
        register_health_check("database", [] { return Database::get().health_check(); });
    }
    if (Cache::is_initialized()) {
        register_health_check("cache", [] { return Cache::get().health_check(); });
    }
    if (Jobs::is_initialized()) {
        register_health_check("jobs", [] { return Jobs::get().health_check(); });
    }
    // Optional dependencies (SMTP, object storage, Kafka) belong here as
    // DEGRADED probes — their outage should show in /health but must NOT
    // pull the pod out of rotation via /ready. Register them once those
    // modules expose a cheap connectivity check, e.g.:
    //   if (Messaging::is_initialized())
    //       register_health_check("kafka", [] { return Messaging::get().health_check(); }, /*critical=*/false);
}

void Application::register_health_check(std::string name, HealthFn probe, bool critical) {
    std::lock_guard<std::mutex> lock(health_mu_);
    health_checks_.push_back({std::move(name), std::move(probe), critical});
}

std::vector<Application::ComponentHealth> Application::health_report() {
    std::vector<ComponentHealth> report;
    std::lock_guard<std::mutex> lock(health_mu_);
    for (const auto& e : health_checks_) {
        bool ok = false;
        try {
            ok = e.probe();
        } catch (...) {
            ok = false;
        }
        report.push_back({e.name, true, ok, e.critical});
    }
    return report;
}

bool Application::all_critical_healthy() {
    std::lock_guard<std::mutex> lock(health_mu_);
    for (const auto& e : health_checks_) {
        if (!e.critical)
            continue;
        try {
            if (!e.probe()) {
                spdlog::warn("{} health check failed", e.name);
                return false;
            }
        } catch (const std::exception& ex) {
            spdlog::warn("{} health check threw: {}", e.name, ex.what());
            return false;
        }
    }
    return true;
}

}  // namespace Core
