#include "platform/db/Pool.hpp"

#include <stdexcept>
#include <utility>

#include <spdlog/spdlog.h>

namespace Database {

void ConnectionPool::apply_session_guards(pqxx::connection& c) {
    if (statement_timeout_.count() <= 0)
        return;
    try {
        pqxx::nontransaction n(c);
        n.exec("SET statement_timeout = " + std::to_string(statement_timeout_.count()));
    } catch (const std::exception& e) {
        // Non-fatal: a connection without statement_timeout is still
        // usable; we just lose the per-query DoS guardrail.
        spdlog::warn("Failed to apply statement_timeout: {}", e.what());
    }
}

ConnectionPool::ConnectionPool(const std::string& conn_str,
                               size_t size,
                               std::chrono::milliseconds timeout,
                               std::chrono::milliseconds stmt_timeout)
    : connection_string_(conn_str), pool_size_(size), acquire_timeout_(timeout), statement_timeout_(stmt_timeout) {
    try {
        for (size_t i = 0; i < pool_size_; ++i) {
            auto conn = std::make_unique<pqxx::connection>(connection_string_);
            apply_session_guards(*conn);
            available_connections_.push(std::move(conn));
        }
        spdlog::info(
            "Database connection pool initialized with {} connections "
            "(acquire_timeout={}ms, statement_timeout={}ms)",
            pool_size_,
            acquire_timeout_.count(),
            statement_timeout_.count());
    } catch (const std::exception& e) {
        spdlog::error("Failed to initialize connection pool: {}", e.what());
        throw;
    }
}

std::unique_ptr<pqxx::connection> ConnectionPool::acquire() {
    std::unique_lock<std::mutex> lock(pool_mutex_);

    const auto can_proceed = [this] {
        return !available_connections_.empty() || (available_connections_.size() + active_connections_) < pool_size_;
    };

    if (!cv_.wait_for(lock, acquire_timeout_, can_proceed)) {
        throw std::runtime_error(
            "Timed out waiting for database connection from pool (size=" + std::to_string(pool_size_) +
            ", active=" + std::to_string(active_connections_.load()) + ")");
    }

    if (!available_connections_.empty()) {
        auto conn = std::move(available_connections_.front());
        available_connections_.pop();
        ++active_connections_;
        return conn;
    }

    // Lazy-fill path: reserve the slot under the lock, then connect
    // outside it so a slow handshake can't block other waiters.
    ++active_connections_;
    lock.unlock();
    try {
        auto conn = std::make_unique<pqxx::connection>(connection_string_);
        apply_session_guards(*conn);
        return conn;
    } catch (...) {
        std::lock_guard<std::mutex> relock(pool_mutex_);
        --active_connections_;
        cv_.notify_one();
        throw;
    }
}

void ConnectionPool::release(std::unique_ptr<pqxx::connection> conn) {
    std::lock_guard<std::mutex> lock(pool_mutex_);

    if (conn && conn->is_open()) {
        available_connections_.push(std::move(conn));
    }
    // else: drop the bad connection silently. pool_size is the cap;
    // acquire() will create a replacement on the next request.

    --active_connections_;
    cv_.notify_one();
}

void ConnectionPool::shutdown() {
    std::unique_lock<std::mutex> lock(pool_mutex_);
    // Drain in-use connections before tearing down. A PooledConnection still
    // alive on another thread calls pool->release() in its dtor; once
    // DatabaseManager resets the pool's unique_ptr that would be a
    // use-after-free. In the correct shutdown order (Drogon loop stopped,
    // handlers finished) active is already 0 — the bounded wait is a safety
    // net, not the happy path.
    if (active_connections_.load() > 0) {
        cv_.wait_for(lock, std::chrono::seconds(5), [this] { return active_connections_.load() == 0; });
        if (active_connections_.load() > 0)
            spdlog::warn("Database pool shutdown with {} connection(s) still in use — potential leak",
                         active_connections_.load());
    }
    while (!available_connections_.empty()) {
        available_connections_.pop();
    }
    spdlog::info("Database connection pool shut down");
}

}  // namespace Database
