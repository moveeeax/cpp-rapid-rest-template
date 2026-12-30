/**
 * @file Subsystems.hpp
 * @brief One initializer per subsystem: each reads its config and brings up
 *        exactly one thing. Application::initialize() owns the order.
 */

#pragma once

#include "app/Core.hpp"
#include "platform/config/Config.hpp"

namespace Core::Boot {

void init_observability(Config::AppConfig& cfg);
void init_database(Config::AppConfig& cfg);
void init_migrations(Config::AppConfig& cfg, InitMode mode);
void init_cache(Config::AppConfig& cfg);
void init_messaging(Config::AppConfig& cfg);
/// Throws if auth.mode=jwt has no usable secret: refuse to start a service that
/// would accept unauthenticated traffic.
void init_security();
/// Also registers the job metrics and, when enabled, the outbox drain.
void init_jobs(Config::AppConfig& cfg);

}  // namespace Core::Boot
