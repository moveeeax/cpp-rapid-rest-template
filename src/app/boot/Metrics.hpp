#pragma once

#include "platform/config/Config.hpp"

namespace Core::Boot {

/// db_pool_active_connections, db_pool_size and, with replicas, db_replica_lag_seconds.
/// Needs Tasks, so the server only.
void register_database_metrics(Config::AppConfig& cfg);

/**
 * @brief jobs_dlq_depth and jobs_queue_depth, by job type (`_total` for the sum).
 *        The queue depth leads: it climbs when submitters outrun the workers,
 *        long before anything reaches the dead-letter queue.
 */
void register_job_metrics(Config::AppConfig& cfg);

}  // namespace Core::Boot
