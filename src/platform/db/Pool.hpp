/**
 * @file Pool.hpp
 * @brief A fixed-size pool of pqxx connections and its RAII borrow.
 */

#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <memory>
#include <mutex>
#include <pqxx/pqxx>
#include <queue>
#include <string>

namespace Database {

/**
 * @brief Connection pool for database connections
 */
class ConnectionPool {
private:
    std::string connection_string_;
    std::queue<std::unique_ptr<pqxx::connection>> available_connections_;
    std::mutex pool_mutex_;
    std::condition_variable cv_;
    size_t pool_size_;
    std::atomic<size_t> active_connections_{0};
    std::chrono::milliseconds acquire_timeout_;
    std::chrono::milliseconds statement_timeout_;

    // Apply session-level guards to a freshly opened connection.
    // statement_timeout is the only guard we set today, but this is the
    // hook for adding lock_timeout, idle_in_transaction_session_timeout, etc.
    void apply_session_guards(pqxx::connection& c);

public:
    /// Re-apply the per-connection session guards (statement_timeout). Call after
    /// code that mutated session state — e.g. a no-transaction migration that did
    /// `SET statement_timeout = 0` — so the next borrower of this pooled
    /// connection doesn't inherit the cleared timeout.
    void reapply_session_guards(pqxx::connection& c) { apply_session_guards(c); }

    /**
     * @brief Construct connection pool
     * @param conn_str PostgreSQL connection string
     * @param size Number of connections in pool
     * @param timeout Max time to wait for a free connection
     * @param stmt_timeout Per-connection PostgreSQL statement_timeout. 0 disables.
     */
    ConnectionPool(const std::string& conn_str,
                   size_t size = 10,
                   std::chrono::milliseconds timeout = std::chrono::seconds(5),
                   std::chrono::milliseconds stmt_timeout = std::chrono::milliseconds(0));

    /**
     * @brief Acquire a connection from the pool.
     * @details Three-way wait: take a queued connection, or — if total
     *          live connections (queued + in-use) is still below pool_size —
     *          create a fresh one on demand. The on-demand path lets the
     *          pool self-heal after release() drops broken connections,
     *          so a network blip can't permanently shrink the pool.
     * @return Unique pointer to a usable connection
     * @throws std::runtime_error if no connection is available within the timeout
     */
    std::unique_ptr<pqxx::connection> acquire();

    /**
     * @brief Release connection back to pool.
     * @details Healthy connections go back on the queue. Broken ones are
     *          dropped — the next acquire() will lazy-fill a replacement.
     *          We deliberately do NOT reconnect synchronously here: a
     *          slow handshake under the mutex blocked every other caller,
     *          and a throwing reconnect used to permanently shrink the
     *          pool until it deadlocked.
     * @param conn Connection to release (may be null or closed)
     */
    void release(std::unique_ptr<pqxx::connection> conn);

    size_t size() const { return pool_size_; }
    size_t active_count() const { return active_connections_.load(); }

    void shutdown();
};

/**
 * @brief RAII wrapper for connection pool
 */
class PooledConnection {
private:
    std::unique_ptr<pqxx::connection> conn;
    ConnectionPool* pool;

public:
    explicit PooledConnection(ConnectionPool& p) : pool(&p) { conn = pool->acquire(); }

    ~PooledConnection() {
        // Both guards: a moved-from instance has conn==null AND pool==null;
        // checking both keeps the dtor correct even if the move invariant
        // ever changes (release on a null pool would be a use-after-free).
        if (conn && pool) {
            pool->release(std::move(conn));
        }
    }

    PooledConnection(const PooledConnection&) = delete;
    PooledConnection& operator=(const PooledConnection&) = delete;

    PooledConnection(PooledConnection&& other) noexcept : conn(std::move(other.conn)), pool(other.pool) {
        other.pool = nullptr;
    }

    pqxx::connection& operator*() { return *conn; }
    pqxx::connection* operator->() { return conn.get(); }
    pqxx::connection* get() { return conn.get(); }
};

}  // namespace Database
