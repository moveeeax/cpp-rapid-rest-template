/**
 * @file Subsystems.cpp
 * @brief Brings up the subsystems, one function each.
 */

#include "app/boot/Subsystems.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>

#include "app/Features.hpp"
#include "app/boot/Metrics.hpp"
#include "platform/cache/Cache.hpp"
#include "platform/db/Database.hpp"
#include "platform/db/Migrations.hpp"
#include "platform/jobs/Jobs.hpp"
#include "platform/jobs/Outbox.hpp"
#include "platform/messaging/Messaging.hpp"
#include "platform/observability/Observability.hpp"
#include "platform/security/Auth.hpp"
#include "platform/security/Idempotency.hpp"
#include "platform/security/PublicPaths.hpp"
#include "platform/security/RateLimit.hpp"
#include "platform/tasks/Tasks.hpp"
#include "platform/utils/Pg.hpp"
#include "platform/utils/Retry.hpp"
#include "platform/utils/Strings.hpp"

namespace Core::Boot {

namespace {

// Walk @p path segments with at() so ANY missing segment lands in the same
// catch — identical semantics to the per-call try/catch blocks this replaced
// (including keeping elements already appended before a mid-array conversion
// failure).
bool read_string_array(Config::AppConfig& cfg, std::initializer_list<const char*> path, std::vector<std::string>& out) {
    try {
        const nlohmann::json* node = &cfg.get_json();
        for (const char* segment : path)
            node = &node->at(segment);
        for (const auto& v : *node)
            out.push_back(v.get<std::string>());
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<std::string> read_replicas(Config::AppConfig& cfg) {
    std::vector<std::string> replicas;
    const char* replica_env = std::getenv("DATABASE_REPLICA_URLS");
    if (replica_env && std::strlen(replica_env) > 0) {
        // Operator-supplied replica URLs need the same bounded connect as
        // the primary — a blackholed replica must fail fast, not hang read
        // traffic for the ~2-min OS SYN-retry window. (The HOSTS form below
        // goes through make_conninfo, which already appends it.)
        for (auto& s : Utils::Strings::split_csv_vec(replica_env)) {
            replicas.push_back(Utils::Pg::with_connect_timeout(s));
        }
        return replicas;
    }
    // Parts form: a CSV of replica HOSTS, assembled into DSNs with the same
    // port/user/dbname/password as the primary — so the password isn't baked
    // into a URL env var (see init_database). Mirrors DATABASE_REPLICA_URLS.
    const char* replica_hosts = std::getenv("DATABASE_REPLICA_HOSTS");
    if (replica_hosts && std::strlen(replica_hosts) > 0) {
        const int port = cfg.get<int>("database.port", "DATABASE_PORT", 5432);
        const std::string user = cfg.get<std::string>("database.user", "DATABASE_USER", "app");
        const std::string name = cfg.get<std::string>("database.name", "DATABASE_NAME", "app");
        const std::string password = cfg.get<std::string>("database.password", "DATABASE_PASSWORD", "");
        for (auto& h : Utils::Strings::split_csv_vec(replica_hosts))
            replicas.push_back(Utils::Pg::make_conninfo(h, port, user, name, password));
        return replicas;
    }
    read_string_array(cfg, {"database", "replicas"}, replicas);
    return replicas;
}

std::vector<std::pair<std::string, int>> read_sentinels(Config::AppConfig& cfg) {
    const char* env = std::getenv("REDIS_SENTINEL_NODES");
    if (env && std::strlen(env) > 0) {
        return Cache::parse_sentinel_nodes_csv(env);
    }
    std::vector<std::pair<std::string, int>> out;
    try {
        auto nodes = cfg.get_json().at("cache").at("sentinel").at("nodes");
        for (const auto& node : nodes) {
            out.emplace_back(node.at("host").get<std::string>(), node.at("port").get<int>());
        }
    } catch (...) {
        out.emplace_back("localhost", 26379);
    }
    return out;
}

std::vector<std::string> read_kafka_topics(Config::AppConfig& cfg) {
    std::vector<std::string> topics;
    if (!read_string_array(cfg, {"messaging", "kafka", "consumer", "topics"}, topics))
        topics.push_back("default_topic");
    return topics;
}

// The outbox table sits inert until a deploy sets an interval. Server only:
// Tasks is not up in the worker, and the drain needs both stores.
void schedule_outbox_drain(Config::AppConfig& cfg) {
    // Tasks is only up in server mode (worker_main runs its own loop), and the
    // drain needs both stores: rows come from Postgres, jobs land in Redis.
    if (!Tasks::is_initialized() || !Database::is_initialized() || !Jobs::is_initialized())
        return;
    const int interval_sec = cfg.get<int>("outbox.drain_interval_sec", "OUTBOX_DRAIN_INTERVAL_SEC", 0);
    if (interval_sec <= 0)
        return;  // opt-in: the outbox table sits inert until a deploy enables draining
    spdlog::info("Transactional outbox drain enabled: every {}s", interval_sec);
    Tasks::schedule_recurring("outbox_drain", std::chrono::seconds(interval_sec), [] {
        if (!Database::is_initialized() || !Jobs::is_initialized())
            return;
        try {
            auto stats = Jobs::Outbox::drain();
            if (stats.failed > 0)
                spdlog::warn("outbox drain: {} row(s) failed to submit (will retry)", stats.failed);
        } catch (const std::exception& e) {
            // DB hiccup — rows stay put, the next tick retries. Losing a tick
            // never loses an event; that's the whole point of the table.
            spdlog::warn("outbox drain failed: {}", e.what());
        }
    });
}

}  // namespace

void init_observability(Config::AppConfig& cfg) {
    auto log_name = cfg.get<std::string>("logging.name", "LOG_NAME", "cpp_api");
    auto log_file = cfg.get<std::string>("logging.file", "LOG_FILE", "logs/app.log");
    auto log_level = cfg.get<std::string>("logging.level", "LOG_LEVEL", "info");
    auto log_format = cfg.get<std::string>("logging.format", "LOG_FORMAT", "text");
    auto metrics_addr = cfg.get<std::string>("observability.metrics_address", "METRICS_ADDRESS", "0.0.0.0:9090");
    auto service_name = cfg.get<std::string>("observability.service_name", "SERVICE_NAME", "cpp_api_service");
    auto otlp_endpoint = cfg.get<std::string>("observability.otlp_endpoint", "OTLP_ENDPOINT", "");
    Observability::initialize(log_name, log_file, metrics_addr, service_name, otlp_endpoint, log_format);
    Observability::get().logger().set_level(log_level);

    // Bind the retries_total counter family. Retry::run stays free of
    // Prometheus headers — it calls into a plain function pointer we
    // hand it here. The lambda captures the family by reference (the
    // Observability singleton outlives every retry call).
    static prometheus::Family<prometheus::Counter>* retries_family = nullptr;
    retries_family = &Observability::get().metrics().create_counter(
        "retries_total", "Transient-error retries, labeled by component and outcome (retried|exhausted)");
    Retry::bind_metrics([](const char* component, const char* outcome) {
        if (retries_family == nullptr)
            return;
        try {
            retries_family->Add({{"component", component}, {"outcome", outcome}}).Increment();
        } catch (...) {}
    });
}

void init_database(Config::AppConfig& cfg) {
    // Prefer a full DATABASE_PRIMARY_URL when given (backward compatible).
    // Otherwise assemble a libpq DSN from discrete parts so the password
    // lives ONLY in DATABASE_PASSWORD and is never materialized into a URL
    // env var (which would leak it via `kubectl exec -- env` / crash dumps).
    auto primary = cfg.get<std::string>("database.primary", "DATABASE_PRIMARY_URL", "");
    if (primary.empty()) {
        const std::string host = cfg.get<std::string>("database.host", "DATABASE_HOST", "localhost");
        const int port = cfg.get<int>("database.port", "DATABASE_PORT", 5432);
        const std::string user = cfg.get<std::string>("database.user", "DATABASE_USER", "app");
        const std::string name = cfg.get<std::string>("database.name", "DATABASE_NAME", "app");
        const std::string password = cfg.get<std::string>("database.password", "DATABASE_PASSWORD", "");
        check_password_value(password);
        primary = Utils::Pg::make_conninfo(host, port, user, name, password);
    } else {
        check_password_safety(primary);
        // A user-supplied URL/DSN also needs a bounded connect, else a
        // blackholed endpoint wedges request threads for ~2 min.
        primary = Utils::Pg::with_connect_timeout(primary);
    }
    int pool_size = cfg.get<int>("database.pool_size", "DB_POOL_SIZE", 10);
    int acquire_ms = cfg.get<int>("database.acquire_timeout_ms", "DB_ACQUIRE_TIMEOUT_MS", 5000);
    // 0 disables the per-connection PostgreSQL statement_timeout. Default
    // 30s is a sensible upper bound for transactional API queries — long
    // analytics/migration queries should run on a separate connection
    // string with timeout cleared.
    int stmt_timeout_ms = cfg.get<int>("database.statement_timeout_ms", "DB_STATEMENT_TIMEOUT_MS", 30000);

    Database::initialize(primary,
                         read_replicas(cfg),
                         pool_size,
                         std::chrono::milliseconds(acquire_ms),
                         std::chrono::milliseconds(stmt_timeout_ms));

    // db_queries_total{op, pool}: makes replica routing visible on the
    // cpp-api Grafana dashboard. Same lifetime contract as retries_total.
    static prometheus::Family<prometheus::Counter>* db_queries_family = nullptr;
    db_queries_family = &Observability::get().metrics().create_counter(
        "db_queries_total", "Database operations by op (read|write|transaction) and serving pool (primary|replica)");
    Database::bind_query_metrics([](const char* op, const char* pool) {
        if (db_queries_family == nullptr)
            return;
        try {
            db_queries_family->Add({{"op", op}, {"pool", pool}}).Increment();
        } catch (...) {}
    });

    // Retry::run sleeps SYNCHRONOUSLY on the calling thread. On the API that
    // thread is a Drogon IO event loop, so a transient DB blip (failover,
    // lock spike) parks the loop for up to (max_attempts-1)*max_delay and
    // stalls UNRELATED requests on the same loop. Keep the request-path
    // defaults tight (2 attempts, 20→200ms ≈ 0.2s worst case) so a hiccup is
    // a brief latency bump, not a correlated cliff. The worker runs DB work
    // off the IO loops — raise DB_RETRY_* there if you want more retries.
    Retry::Policy p;
    p.max_attempts = cfg.get<int>("database.retry.max_attempts", "DB_RETRY_MAX_ATTEMPTS", 2);
    p.base_delay_ms = cfg.get<int>("database.retry.base_delay_ms", "DB_RETRY_BASE_DELAY_MS", 20);
    p.max_delay_ms = cfg.get<int>("database.retry.max_delay_ms", "DB_RETRY_MAX_DELAY_MS", 200);
    p.jitter = cfg.get<bool>("database.retry.jitter", "DB_RETRY_JITTER", true);
    Database::get().set_retry_policy(p);
}

void init_migrations(Config::AppConfig& cfg, InitMode mode) {
    // MigrateOnly always runs — DB_MIGRATIONS_ENABLED is a runtime hint for
    // the main app (where migrations are usually handled by a dedicated
    // init container).
    bool enabled =
        (mode == InitMode::MigrateOnly) || cfg.get<bool>("database.migrations_enabled", "DB_MIGRATIONS_ENABLED", true);
    if (!enabled)
        return;
    auto dir = cfg.get<std::string>("database.migrations_dir", "DB_MIGRATIONS_DIR", "migrations");
    Migrations::initialize(dir);
}

void init_cache(Config::AppConfig& cfg) {
    bool use_sentinel = cfg.get<bool>("cache.use_sentinel", "REDIS_USE_SENTINEL", false);
    int pool_size = cfg.get<int>("cache.pool_size", "CACHE_POOL_SIZE", 10);
    auto password = cfg.get<std::string>("cache.password", "REDIS_PASSWORD", "");
    auto sentinel_password = cfg.get<std::string>("cache.sentinel.password", "REDIS_SENTINEL_PASSWORD", password);
    // Default 500ms — tight enough to fail a dead master quickly, but
    // generous enough for EVAL / SMEMBERS / large values under load.
    // Tune down in hot paths and up for analytics / big keyspaces.
    int socket_timeout_ms = cfg.get<int>("cache.socket_timeout_ms", "REDIS_SOCKET_TIMEOUT_MS", 500);
    int pool_wait_ms = cfg.get<int>("cache.pool_wait_timeout_ms", "REDIS_POOL_WAIT_TIMEOUT_MS", 500);
    auto sock_to = std::chrono::milliseconds(std::max(1, socket_timeout_ms));
    auto pool_to = std::chrono::milliseconds(std::max(1, pool_wait_ms));
    // Logical Redis DB index — REQUIRED whenever this Redis instance is
    // shared with another app (see docs/CONFIG.md): without it, queue/
    // rate-limit/idempotency/session keys collide with the other app's
    // identically named keys. Authoritative over any "/N" in cache.url
    // (parse_redis_url does not read one).
    int redis_db = cfg.get<int>("cache.db", "REDIS_DB", 0);

    if (use_sentinel) {
        auto master = cfg.get<std::string>("cache.sentinel.master_name", "REDIS_MASTER_NAME", "mymaster");
        Cache::initialize_with_sentinel(
            master, read_sentinels(cfg), pool_size, password, sentinel_password, sock_to, pool_to, redis_db);
    } else {
        auto url = cfg.get<std::string>("cache.url", "REDIS_URL", "tcp://127.0.0.1:6379");
        Cache::initialize(url, pool_size, password, sock_to, pool_to, redis_db);
    }
}

void init_messaging(Config::AppConfig& cfg) {
    if (!cfg.get<bool>("messaging.enabled", "MESSAGING_ENABLED", false))
        return;

    Messaging::initialize();
    auto brokers = cfg.get<std::string>("messaging.kafka.brokers", "KAFKA_BROKERS", "localhost:9092");

    if (cfg.get<bool>("messaging.kafka.producer.enabled", "KAFKA_PRODUCER_ENABLED", false)) {
        auto producer_id =
            cfg.get<std::string>("messaging.kafka.producer.client_id", "KAFKA_PRODUCER_ID", "cpp_producer");
        Messaging::get().initialize_producer(brokers, producer_id);
    }
    if (cfg.get<bool>("messaging.kafka.consumer.enabled", "KAFKA_CONSUMER_ENABLED", false)) {
        auto group_id =
            cfg.get<std::string>("messaging.kafka.consumer.group_id", "KAFKA_GROUP_ID", "cpp_consumer_group");
        Messaging::get().initialize_consumer(brokers, group_id, read_kafka_topics(cfg));
    }
}

void init_security() {
    std::string paths;
    for (const auto& feature : Features::all()) {
        if (*feature.public_paths)
            paths += (paths.empty() ? "" : ",") + std::string(feature.public_paths);
    }
    Security::PublicPaths::set_feature_paths(paths);
    Security::Auth::initialize();
    Security::RateLimit::initialize();
    Security::Idempotency::initialize();
}

void init_jobs(Config::AppConfig& cfg) {
    if (!cfg.get<bool>("jobs.enabled", "JOBS_ENABLED", false))
        return;
    long ttl = cfg.get<int>("jobs.result_ttl", "JOBS_RESULT_TTL", 86400);
    int retries = cfg.get<int>("jobs.max_retries", "JOBS_MAX_RETRIES", 3);
    Jobs::initialize(ttl, retries);
    // Reliability knobs (opt-in; 0 keeps the legacy immediate-requeue /
    // no-lease behaviour). promote_due_jobs() / reap_expired_leases() are
    // driven from the worker loop.
    const int backoff_base = cfg.get<int>("jobs.retry_backoff_base_ms", "JOBS_RETRY_BACKOFF_BASE_MS", 0);
    const int backoff_max = cfg.get<int>("jobs.retry_backoff_max_ms", "JOBS_RETRY_BACKOFF_MAX_MS", 60000);
    const int visibility = cfg.get<int>("jobs.visibility_timeout_sec", "JOBS_VISIBILITY_TIMEOUT_SEC", 0);
    Jobs::get().set_retry_backoff(backoff_base, backoff_max);
    Jobs::get().set_visibility_timeout(visibility);
    register_job_metrics(cfg);
    schedule_outbox_drain(cfg);
}

}  // namespace Core::Boot
