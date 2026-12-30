/**
 * @file Metrics.cpp
 * @brief Gauges refreshed by periodic tasks.
 */

#include "app/boot/Metrics.hpp"

#include <algorithm>
#include <chrono>
#include <memory>
#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include <spdlog/spdlog.h>

#include "platform/db/Database.hpp"
#include "platform/jobs/Jobs.hpp"
#include "platform/observability/Observability.hpp"
#include "platform/tasks/Tasks.hpp"

namespace Core::Boot {

namespace {

// One registrar for both job depth gauges: the same bookkeeping over a
// different Redis keyspace.
using DepthFn = std::unordered_map<std::string, long> (*)();

void register_depth_metric(Config::AppConfig& cfg,
                           const char* gauge_name,
                           const char* gauge_help,
                           const char* refresh_conf_key,
                           const char* refresh_env_var,
                           const char* task_name,
                           DepthFn depth_fn) {
    if (!Observability::is_initialized() || !Tasks::is_initialized())
        return;
    auto& family = Observability::get().metrics().create_gauge(gauge_name, gauge_help);
    int refresh_sec = cfg.get<int>(refresh_conf_key, refresh_env_var, 10);
    // Per-registration "every type ever published" set, so a queue that
    // DRAINS gets reset to 0 — depth_fn omits empty types, so without this
    // the gauge for a now-empty type sticks at its last value.
    // Owned by the lambda (shared_ptr by value), so it's fresh on each
    // Core init and freed when Tasks drops the task — no cross-reinit leak
    // (a function-local static would have leaked one test's types into the
    // next in a long-lived test binary).
    auto ever_seen = std::make_shared<std::unordered_set<std::string>>();
    Tasks::schedule_recurring(task_name, std::chrono::seconds(refresh_sec), [&family, ever_seen, depth_fn] {
        // `family` is owned by the Observability registry. Shutdown order
        // (Tasks before Observability) plus app().quit() before
        // Core::shutdown() means the timer is stopped while the loop is
        // already idle, so `family` outlives every tick. The guard is
        // defense-in-depth: if a tick ever raced teardown, bail before
        // touching the family rather than dereferencing a freed registry.
        if (!Observability::is_initialized() || !Jobs::is_initialized())
            return;
        auto per_type = depth_fn();
        long total = 0;
        for (const auto& [type, depth] : per_type) {
            family.Add({{"type", type}}).Set(static_cast<double>(depth));
            ever_seen->insert(type);
            total += depth;
        }
        for (const auto& type : *ever_seen) {
            if (per_type.find(type) == per_type.end())
                family.Add({{"type", type}}).Set(0.0);
        }
        family.Add({{"type", "_total"}}).Set(static_cast<double>(total));
    });
}

void register_dlq_metric(Config::AppConfig& cfg) {
    register_depth_metric(cfg,
                          "jobs_dlq_depth",
                          "Current depth of the jobs dead-letter queue by type "
                          "(special label type=\"_total\" for the aggregate)",
                          "jobs.dlq_metric_refresh_sec",
                          "JOBS_DLQ_METRIC_REFRESH_SEC",
                          "jobs_dlq_depth_refresh",
                          [] { return Jobs::get().dlq_depth_by_type(); });
}

void register_queue_depth_metric(Config::AppConfig& cfg) {
    register_depth_metric(cfg,
                          "jobs_queue_depth",
                          "Current depth of the waiting jobs queue by type "
                          "(special label type=\"_total\" for the aggregate)",
                          "jobs.queue_metric_refresh_sec",
                          "JOBS_QUEUE_METRIC_REFRESH_SEC",
                          "jobs_queue_depth_refresh",
                          [] { return Jobs::get().queue_depth_by_type(); });
}

// Refreshed every N seconds (the counts are cheap atomics — no DB round-trip).
void register_db_pool_metric(Config::AppConfig& cfg) {
    if (!Observability::is_initialized() || !Tasks::is_initialized() || !Database::is_initialized())
        return;
    auto& active_family = Observability::get().metrics().create_gauge(
        "db_pool_active_connections", "In-use database connections by pool (saturation = this / db_pool_size)");
    auto& size_family =
        Observability::get().metrics().create_gauge("db_pool_size", "Configured database connection pool size by pool");
    int refresh_sec = cfg.get<int>("database.pool_metric_refresh_sec", "DB_POOL_METRIC_REFRESH_SEC", 10);
    Tasks::schedule_recurring(
        "db_pool_metric_refresh", std::chrono::seconds(refresh_sec), [&active_family, &size_family] {
            if (!Observability::is_initialized() || !Database::is_initialized())
                return;
            auto& db = Database::get();
            active_family.Add({{"pool", "primary"}}).Set(static_cast<double>(db.primary_pool_active()));
            size_family.Add({{"pool", "primary"}}).Set(static_cast<double>(db.primary_pool_size()));
            if (db.replica_count() > 0) {
                active_family.Add({{"pool", "replica"}}).Set(static_cast<double>(db.replica_pool_active()));
                size_family.Add({{"pool", "replica"}}).Set(static_cast<double>(db.replica_pool_size()));
            }
        });
}

// A climbing value means read-after-write reads can serve stale rows (the
// "I just saved it but it's gone" ghost); alert on it. Only registered when
// replicas are configured — the primary has no replay timestamp (the query
// returns NULL there). The round-robin read lands on some replica each tick,
// so with several replicas the gauge reports whichever it hit; that's enough
// to catch a lagging fleet.
void register_replication_lag_metric(Config::AppConfig& cfg) {
    if (!Observability::is_initialized() || !Tasks::is_initialized() || !Database::is_initialized())
        return;
    if (Database::get().replica_count() == 0)
        return;
    auto& family = Observability::get().metrics().create_gauge(
        "db_replica_lag_seconds", "Read-replica replication lag behind the primary, in seconds");
    int refresh_sec = cfg.get<int>("database.replica_lag_metric_refresh_sec", "DB_REPLICA_LAG_METRIC_REFRESH_SEC", 15);
    Tasks::schedule_recurring("db_replica_lag_refresh", std::chrono::seconds(refresh_sec), [&family] {
        if (!Observability::is_initialized() || !Database::is_initialized())
            return;
        try {
            // Raw replica connection, NOT execute_read: this fires every
            // refresh_sec forever, and the traced path minted an orphan
            // root "db.read" trace per tick (~5.7k garbage traces/day per
            // pod). Same reasoning as the probe-endpoint tracing exclusion
            // in platform/http/Middleware.cpp — internal maintenance must not trace.
            auto lag = Database::get().with_replica_connection([](pqxx::connection& c) -> std::optional<double> {
                pqxx::nontransaction txn(c);
                // pg_last_xact_replay_timestamp() alone measures "time since the
                // last replayed COMMIT" — on an idle primary that grows without
                // bound even though the replica is perfectly caught up (observed
                // in prod: 5.5 h of "lag" on a quiet database). Compare the LSNs
                // first: received == replayed means zero lag, whatever the clock
                // says. Only when the replica genuinely trails does the timestamp
                // difference mean anything.
                auto r = txn.exec(
                    "SELECT CASE"
                    "         WHEN NOT pg_is_in_recovery() THEN NULL"
                    "         WHEN pg_last_wal_receive_lsn() = pg_last_wal_replay_lsn() THEN 0"
                    "         ELSE EXTRACT(EPOCH FROM (now() - pg_last_xact_replay_timestamp()))"
                    "       END::float8 AS lag");
                if (r.empty() || r[0]["lag"].is_null())
                    return std::nullopt;  // landed on the primary / nothing replayed yet
                return r[0]["lag"].template as<double>();
            });
            if (lag)
                family.Add({}).Set(std::max(0.0, *lag));  // clamp tiny clock-skew negatives
        } catch (const std::exception& e) {
            spdlog::warn("db_replica_lag refresh failed: {}", e.what());
        }
    });
}

}  // namespace

void register_database_metrics(Config::AppConfig& cfg) {
    register_db_pool_metric(cfg);
    register_replication_lag_metric(cfg);
}

void register_job_metrics(Config::AppConfig& cfg) {
    register_dlq_metric(cfg);
    register_queue_depth_metric(cfg);
}

}  // namespace Core::Boot
