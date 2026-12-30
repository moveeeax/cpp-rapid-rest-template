#include "platform/db/Database.hpp"

#include <utility>

namespace Database {

namespace {

// Bound on the main thread, read from every IO/worker thread: atomic to
// publish the pointer without a data race.
std::atomic<QueryMetricFn> query_metric_sink_{nullptr};

std::unique_ptr<DatabaseManager> global_db = nullptr;

}  // namespace

void bind_query_metrics(QueryMetricFn fn) {
    query_metric_sink_.store(fn, std::memory_order_relaxed);
}

void reset_query_metrics() {
    query_metric_sink_.store(nullptr, std::memory_order_relaxed);
}

void inc_query_metric_(const char* op, const char* pool) {
    if (auto fn = query_metric_sink_.load(std::memory_order_relaxed)) {
        try {
            fn(op, pool);
        } catch (...) {}
    }
}

const char* isolation_sql(IsolationLevel level) {
    switch (level) {
        case IsolationLevel::ReadCommitted:
            return "SET TRANSACTION ISOLATION LEVEL READ COMMITTED";
        case IsolationLevel::RepeatableRead:
            return "SET TRANSACTION ISOLATION LEVEL REPEATABLE READ";
        case IsolationLevel::Serializable:
            return "SET TRANSACTION ISOLATION LEVEL SERIALIZABLE";
    }
    return "SET TRANSACTION ISOLATION LEVEL READ COMMITTED";
}

void DatabaseManager::initialize(const std::string& primary_conn,
                                 const std::vector<std::string>& replica_conns,
                                 size_t pool_size,
                                 std::chrono::milliseconds acquire_timeout,
                                 std::chrono::milliseconds statement_timeout) {
    if (initialized_) {
        throw std::runtime_error("Database already initialized");
    }

    primary_pool_ = std::make_unique<ConnectionPool>(primary_conn, pool_size, acquire_timeout, statement_timeout);
    spdlog::info("Primary database pool initialized");

    // Replicas are an OPTIONAL read optimization — a replica that is
    // down/lagging at boot must not take the whole service with it
    // (verified the hard way: a stopped replica container crash-looped
    // the app even though the primary was healthy). Warn and continue;
    // execute_read falls back to the primary.
    for (const auto& replica_conn : replica_conns) {
        try {
            replica_pools_.push_back(
                std::make_unique<ConnectionPool>(replica_conn, pool_size, acquire_timeout, statement_timeout));
        } catch (const std::exception& e) {
            spdlog::warn("Replica pool unavailable — continuing without it (reads go to primary): {}", e.what());
        }
    }

    if (!replica_pools_.empty()) {
        spdlog::info("Initialized {} replica pool(s)", replica_pools_.size());
    }

    initialized_ = true;
}

PooledConnection DatabaseManager::get_primary() {
    if (!initialized_ || !primary_pool_) {
        throw std::runtime_error("Database not initialized");
    }
    return PooledConnection(*primary_pool_);
}

PooledConnection DatabaseManager::get_replica() {
    if (!initialized_) {
        throw std::runtime_error("Database not initialized");
    }
    return PooledConnection(pick_replica_pool_());
}

ConnectionPool* DatabaseManager::primary_pool_or_throw_() {
    if (!initialized_ || !primary_pool_)
        throw std::runtime_error("Database not initialized");
    return primary_pool_.get();
}

ConnectionPool& DatabaseManager::replica_pool_or_throw_() {
    if (!initialized_)
        throw std::runtime_error("Database not initialized");
    return pick_replica_pool_();
}

ConnectionPool& DatabaseManager::pick_replica_pool_() {
    if (replica_pools_.empty())
        return *primary_pool_;
    size_t idx = current_replica_.fetch_add(1, std::memory_order_relaxed) % replica_pools_.size();
    return *replica_pools_[idx];
}

bool DatabaseManager::health_check() {
    try {
        auto conn = get_primary();
        pqxx::nontransaction ntxn(*conn);
        ntxn.exec("SELECT 1");
        return true;
    } catch (const std::exception& e) {
        spdlog::error("Database health check failed: {}", e.what());
        return false;
    }
}

void DatabaseManager::shutdown() {
    if (initialized_) {
        spdlog::info("Shutting down database manager");

        for (auto& replica : replica_pools_) {
            replica->shutdown();
        }
        replica_pools_.clear();

        if (primary_pool_) {
            primary_pool_->shutdown();
            primary_pool_.reset();
        }

        initialized_ = false;
    }
}

size_t DatabaseManager::replica_pool_active() const {
    size_t n = 0;
    for (const auto& r : replica_pools_)
        n += r->active_count();
    return n;
}

size_t DatabaseManager::replica_pool_size() const {
    size_t n = 0;
    for (const auto& r : replica_pools_)
        n += r->size();
    return n;
}

void initialize(const std::string& primary_conn,
                const std::vector<std::string>& replica_conns,
                size_t pool_size,
                std::chrono::milliseconds acquire_timeout,
                std::chrono::milliseconds statement_timeout) {
    if (global_db != nullptr) {
        throw std::runtime_error("Database already initialized");
    }
    global_db = std::make_unique<DatabaseManager>();
    global_db->initialize(primary_conn, replica_conns, pool_size, acquire_timeout, statement_timeout);
}

DatabaseManager& get() {
    if (global_db == nullptr) {
        throw std::runtime_error("Database not initialized");
    }
    return *global_db;
}

bool is_initialized() {
    return global_db != nullptr && global_db->is_initialized();
}

void shutdown() {
    if (global_db) {
        global_db->shutdown();
        global_db.reset();
    }
}

void install_for_testing(std::unique_ptr<DatabaseManager> fake) {
    global_db = std::move(fake);
}
void reset_for_testing() {
    global_db.reset();
}

}  // namespace Database
