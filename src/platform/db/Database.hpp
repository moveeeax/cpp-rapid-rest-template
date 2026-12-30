/**
 * @file Database.hpp
 * @brief PostgreSQL access: a primary pool, optional replica pools, and the
 *        execute_* entry points repositories call with their statements.
 */

#pragma once

#include <atomic>
#include <chrono>
#include <cstddef>
#include <memory>
#include <pqxx/pqxx>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <spdlog/spdlog.h>

#include "platform/db/Pool.hpp"
#include "platform/db/Transaction.hpp"
#include "platform/utils/Retry.hpp"

namespace Database {

// Pluggable query-counter sink, mirroring Retry::bind_metrics: Core wires a
// Prometheus counter here (db_queries_total{op, pool}) without this header
// depending on prometheus. The pool label is the live answer to "are reads
// actually hitting the replica?".
using QueryMetricFn = void (*)(const char* op, const char* pool);

void bind_query_metrics(QueryMetricFn fn);
/// Unbind before Observability teardown: the sink points into its registry.
void reset_query_metrics();
void inc_query_metric_(const char* op, const char* pool);

/**
 * @brief PostgreSQL transaction isolation level
 * @details Maps to standard SQL isolation levels. Choose the weakest level
 *          that satisfies your invariants:
 *          - ReadCommitted: default. Each statement sees a snapshot at its start.
 *          - RepeatableRead: snapshot at transaction start. Use for read-modify-write
 *            on the same row.
 *          - Serializable: full serializability. Use for cross-row invariants;
 *            be ready to retry on serialization_failure (40001).
 */
enum class IsolationLevel {
    ReadCommitted,
    RepeatableRead,
    Serializable,
};

const char* isolation_sql(IsolationLevel level);

/**
 * @brief Database manager with primary and replica support
 */
class DatabaseManager {
private:
    std::unique_ptr<ConnectionPool> primary_pool_;
    std::vector<std::unique_ptr<ConnectionPool>> replica_pools_;
    std::atomic<size_t> current_replica_{0};
    bool initialized_ = false;
    Retry::Policy retry_policy_;

public:
    // Polymorphic so tests can substitute a fake for the singleton via
    // Database::install_for_testing (mirrors Cache::CacheManager). The
    // execute_* entry points are templates and stay non-virtual; the seam
    // is the test_transaction_() hook below plus the few non-template
    // operations (is_initialized/health_check) application code calls.
    virtual ~DatabaseManager() = default;

    void set_retry_policy(const Retry::Policy& p) { retry_policy_ = p; }
    const Retry::Policy& retry_policy() const { return retry_policy_; }

    void initialize(const std::string& primary_conn,
                    const std::vector<std::string>& replica_conns = {},
                    size_t pool_size = 10,
                    std::chrono::milliseconds acquire_timeout = std::chrono::seconds(5),
                    std::chrono::milliseconds statement_timeout = std::chrono::milliseconds(0));

    PooledConnection get_primary();

    PooledConnection get_replica();

    /**
     * @brief Internal core: open a transaction of TxnT on the given pool and run @p func.
     *        @p classifier controls retry semantics; @p span_name labels the OTel span.
     */
    template <typename TxnT, typename Func, typename Pred>
    auto execute_with_(ConnectionPool& pool,
                       Pred classifier,
                       const char* span_name,
                       const char* pool_label,
                       Func&& func,
                       IsolationLevel level = IsolationLevel::ReadCommitted)
        -> decltype(func(std::declval<detail::TracingTxn<TxnT>&>())) {
        detail::AutoSpan _span(span_name, pool_label);
        // Strip the "db." prefix for the metric op label, but only if it's
        // actually there — don't blindly skip 3 chars (UB on a shorter name).
        const char* op_label = std::string_view{span_name}.starts_with("db.") ? span_name + 3 : span_name;
        inc_query_metric_(op_label, pool_label);
        return Retry::run(
            [&] {
                PooledConnection conn(pool);
                TxnT txn(*conn);
                if constexpr (std::is_same_v<TxnT, pqxx::work>) {
                    if (level != IsolationLevel::ReadCommitted) {
                        txn.exec(isolation_sql(level));
                    }
                }
                try {
                    // The proxy records every statement onto the db.* span
                    // (placeholders only — exec_params keeps values out).
                    detail::TracingTxn<TxnT> traced(txn, _span.span_);
                    auto result = func(traced);
                    txn.commit();
                    return result;
                } catch (const std::exception& e) {
                    if (!classifier(e)) {
                        spdlog::error("[{}] transaction failed: {}", span_name, e.what());
                    }
                    throw;
                }
            },
            classifier,
            retry_policy_,
            span_name);
    }

    /**
     * @brief Conservative write: only 40001/40P01 retried (PG-confirmed
     *        rollbacks). Connection-class errors NOT retried — a commit in
     *        flight could have landed on the server, retry would double-insert.
     */
    template <typename Func>
    auto execute_write(Func&& func) -> decltype(func(std::declval<detail::TracingTxn<pqxx::work>&>())) {
        if (auto* fake = test_transaction_("db.write", "primary"))
            return run_faked_<pqxx::work>(*fake, std::forward<Func>(func));
        return execute_with_<pqxx::work>(*primary_pool_or_throw_(),
                                         &Retry::is_transient_pqxx_write,
                                         "db.write",
                                         "primary",
                                         std::forward<Func>(func));
    }

    /**
     * @brief Like execute_write but uses the liberal read-style classifier.
     *        Safe ONLY for idempotent writes (UPSERT, DELETE by PK, etc.).
     */
    template <typename Func>
    auto execute_write_idempotent(Func&& func) -> decltype(func(std::declval<detail::TracingTxn<pqxx::work>&>())) {
        if (auto* fake = test_transaction_("db.write.idempotent", "primary"))
            return run_faked_<pqxx::work>(*fake, std::forward<Func>(func));
        return execute_with_<pqxx::work>(*primary_pool_or_throw_(),
                                         &Retry::is_transient_pqxx_read,
                                         "db.write.idempotent",
                                         "primary",
                                         std::forward<Func>(func));
    }

    /**
     * @brief Run multiple statements in a single transaction at @p level.
     */
    template <typename Func>
    auto execute_transaction(IsolationLevel level, Func&& func)
        -> decltype(func(std::declval<detail::TracingTxn<pqxx::work>&>())) {
        if (auto* fake = test_transaction_("db.transaction", "primary"))
            return run_faked_<pqxx::work>(*fake, std::forward<Func>(func));
        return execute_with_<pqxx::work>(*primary_pool_or_throw_(),
                                         &Retry::is_transient_pqxx_write,
                                         "db.transaction",
                                         "primary",
                                         std::forward<Func>(func),
                                         level);
    }

    /// Convenience overload — defaults to ReadCommitted.
    template <typename Func>
    auto execute_transaction(Func&& func) -> decltype(func(std::declval<detail::TracingTxn<pqxx::work>&>())) {
        return execute_transaction(IsolationLevel::ReadCommitted, std::forward<Func>(func));
    }

    /// Borrow a PRIMARY connection and hand the RAW pqxx::connection to @p func —
    /// no transaction wrapper, no retry, no tracing. For the rare statement that
    /// must run in autocommit (CREATE INDEX CONCURRENTLY in a no-transaction
    /// migration). The pool's session guards (statement_timeout) are re-applied
    /// when func returns, so a `SET statement_timeout = 0` can't leak to the next
    /// borrower. Most callers want execute_write/execute_read instead.
    template <typename Func>
    auto with_primary_connection(Func&& func) -> decltype(func(std::declval<pqxx::connection&>())) {
        return with_raw_connection_(*primary_pool_or_throw_(), std::forward<Func>(func));
    }

    /// Replica twin of with_primary_connection: borrow a connection from the
    /// round-robin replica pool and hand the RAW pqxx::connection to @p func —
    /// no transaction wrapper, no retry, NO TRACING. For internal maintenance
    /// reads that run on a timer (the replica-lag gauge refresh): routing those
    /// through execute_read minted an orphan root "db.read" trace every tick —
    /// thousands of garbage traces a day per pod. Throws when no replicas are
    /// configured, same as execute_read's replica path.
    template <typename Func>
    auto with_replica_connection(Func&& func) -> decltype(func(std::declval<pqxx::connection&>())) {
        return with_raw_connection_(replica_pool_or_throw_(), std::forward<Func>(func));
    }

    /**
     * @brief Read that MUST observe the latest committed write — always runs on
     *        the primary, never a (possibly lagging) replica. Use right after a
     *        write when the same request/job re-reads the row it just wrote
     *        (read-after-write); on an HA cluster a replica can otherwise return
     *        a stale row or a not-yet-replicated "not found".
     */
    template <typename Func>
    auto execute_read_primary(Func&& func)
        -> decltype(func(std::declval<detail::TracingTxn<pqxx::read_transaction>&>())) {
        if (auto* fake = test_transaction_("db.read", "primary"))
            return run_faked_<pqxx::read_transaction>(*fake, std::forward<Func>(func));
        return execute_with_<pqxx::read_transaction>(
            *primary_pool_or_throw_(), &Retry::is_transient_pqxx_read, "db.read", "primary", std::forward<Func>(func));
    }

    template <typename Func>
    auto execute_read(Func&& func) -> decltype(func(std::declval<detail::TracingTxn<pqxx::read_transaction>&>())) {
        // Pool label "replica": the routing INTENT of this entry point, which
        // is what a fake wants to observe (vs execute_read_primary's
        // "primary") — production may still fall back below.
        if (auto* fake = test_transaction_("db.read", "replica"))
            return run_faked_<pqxx::read_transaction>(*fake, std::forward<Func>(func));
        if (replica_pools_.empty()) {
            return execute_read_primary(std::forward<Func>(func));
        }
        // Replica path with a one-shot primary fallback: if the replica
        // fails past the retry budget mid-flight, a read must degrade to
        // the primary, not surface as a 500. Reads are idempotent, so the
        // duplicate attempt is safe. (func is invoked at most once per
        // path — no forward on the first call so it stays reusable.)
        try {
            return execute_with_<pqxx::read_transaction>(
                replica_pool_or_throw_(), &Retry::is_transient_pqxx_read, "db.read", "replica", func);
        } catch (const std::exception& e) {
            spdlog::warn("execute_read via replica failed ({}); falling back to primary", e.what());
            return execute_read_primary(std::forward<Func>(func));
        }
    }

protected:
    /**
     * @brief Test seam hook, consulted ONCE per execute_* call — at the
     *        connection-acquisition point, never per statement or per row.
     *        The base implementation returns nullptr (a single predicted
     *        virtual call, then the untouched production path). A test fake
     *        (DatabaseManager subclass installed via install_for_testing)
     *        returns an ErasedTxn to run the transaction body against —
     *        no pool, no pqxx::connection, no retry, no tracing.
     * @param op   span-style operation label ("db.write", "db.read", ...)
     * @param pool routing intent ("primary" / "replica") — lets a fake
     *             assert read-routing without live replicas.
     */
    virtual detail::ErasedTxn* test_transaction_(const char* op, const char* pool) {
        (void)op;
        (void)pool;
        return nullptr;
    }

private:
    /// Fake path of the execute_* family (tests only): hand @p func a
    /// TracingTxn backed by @p fake instead of a live transaction.
    template <typename TxnT, typename Func>
    auto run_faked_(detail::ErasedTxn& fake, Func&& func) -> decltype(func(std::declval<detail::TracingTxn<TxnT>&>())) {
        detail::TracingTxn<TxnT> traced(fake);
        return func(traced);
    }

    /// Shared body of with_primary_connection / with_replica_connection:
    /// borrow a raw connection from @p pool, re-applying the pool's session
    /// guards (statement_timeout) when @p func returns — even on throw.
    template <typename Func>
    auto with_raw_connection_(ConnectionPool& pool, Func&& func) -> decltype(func(std::declval<pqxx::connection&>())) {
        PooledConnection conn(pool);
        struct GuardRestore {
            ConnectionPool& p;
            pqxx::connection& c;
            ~GuardRestore() {
                try {
                    p.reapply_session_guards(c);
                } catch (...) {}
            }
        } restore{pool, *conn};
        return func(*conn);
    }

    ConnectionPool* primary_pool_or_throw_();

    ConnectionPool& replica_pool_or_throw_();

    // Single source of truth for replica selection: round-robin across the
    // replica pools, falling back to the primary when none are configured.
    ConnectionPool& pick_replica_pool_();

public:
    virtual bool health_check();

    void shutdown();

    virtual bool is_initialized() const { return initialized_; }

    // ── Pool saturation introspection ─────────────────────────────────────
    // The connection pool already tracks active_count()/size(); these surface
    // them so Core can export db_pool_* gauges. Saturation (active/size → 1.0)
    // is the leading indicator that acquire() is about to start timing out —
    // the cause the HighP99Latency alert tells operators to check first.
    size_t primary_pool_active() const { return primary_pool_ ? primary_pool_->active_count() : 0; }
    size_t primary_pool_size() const { return primary_pool_ ? primary_pool_->size() : 0; }
    size_t replica_count() const { return replica_pools_.size(); }
    size_t replica_pool_active() const;
    size_t replica_pool_size() const;
};

void initialize(const std::string& primary_conn,
                const std::vector<std::string>& replica_conns = {},
                size_t pool_size = 10,
                std::chrono::milliseconds acquire_timeout = std::chrono::seconds(5),
                std::chrono::milliseconds statement_timeout = std::chrono::milliseconds(0));
DatabaseManager& get();
bool is_initialized();
void shutdown();

// ── Test seam ────────────────────────────────────────────────────────────────
// Swap the global database for a fake (DatabaseManager subclass overriding
// is_initialized/health_check/test_transaction_) so DB-touching logic is
// unit-testable without a live Postgres. Mirrors Cache::install_for_testing;
// call reset_for_testing() in TearDown. See tests/unit/test_database_seam.cpp.
//
// Scope (honest): the seam covers the execute_* family (statement templates +
// call counts against empty pqxx::results) and the non-template ops. It does
// NOT cover with_primary_connection / with_replica_connection (raw
// pqxx::connection — unfakeable without a server) or row data in results;
// both need the Phase 2 de-inline of the row/result layer.
void install_for_testing(std::unique_ptr<DatabaseManager> fake);
void reset_for_testing();

}  // namespace Database
