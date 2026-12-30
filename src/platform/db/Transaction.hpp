/**
 * @file Transaction.hpp
 * @brief What a repository callback receives: the tracing proxy over a pqxx
 *        transaction, its db.* span, and the statement-level test seam.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <pqxx/pqxx>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include <opentelemetry/trace/provider.h>

namespace Database {

namespace detail {

// RAII helper: opens a `db.<op>` child span if tracing is up. The parent
// comes from the active OTel RuntimeContext: the HTTP tracing middleware
// (Api.hpp) and the worker's job span both attach their span there, so
// db.* spans nest under the request / job instead of floating as orphan
// single-span traces. `pool` says which pool actually served the call —
// the answer to "are reads really hitting the replica?" lives right on
// the span.
struct AutoSpan {
    opentelemetry::nostd::shared_ptr<opentelemetry::trace::Span> span_;
    AutoSpan(const char* name, const char* pool) {
        // Read the GLOBAL provider (Observability::initialize installs it via
        // Provider::SetTracerProvider) instead of including Observability.hpp —
        // that header drags the whole OTel SDK + exporters + prometheus into
        // every TU that touches the database. Before initialization this
        // yields the no-op tracer, so spans cost nothing.
        auto tracer = opentelemetry::trace::Provider::GetTracerProvider()->GetTracer("db");
        span_ = tracer->StartSpan(name, {{"db.system", "postgresql"}, {"db.pool", pool}});
    }
    ~AutoSpan() {
        if (span_)
            span_->End();
    }
};

/**
 * @brief Non-template statement primitives — the crossing point of the
 *        Database test seam (mirrors Cache::install_for_testing).
 *
 * execute_read/execute_write/execute_transaction are templates over the
 * repository callback, so they cannot be virtual themselves. What CAN be
 * type-erased is the statement layer underneath: TracingTxn already funnels
 * every repository call into "exec(query)" or "exec(query, pqxx::params)" —
 * both non-template. A DatabaseManager subclass (tests only) returns an
 * ErasedTxn from test_transaction_() and the whole execute_* pipeline runs
 * against it with no pool, no connection, no live Postgres.
 *
 * Production never touches this: the real path keeps its direct pqxx calls
 * (one nullptr check per execute_* call at the connection-acquisition point,
 * zero virtual dispatch per statement/row).
 *
 * Limits (honest): a fake can only return pqxx::result objects it can
 * construct — i.e. the EMPTY result. Enough to prove substitution, count
 * calls and inspect query templates; not enough to fake row data. Faking
 * populated results requires de-inlining the row/result layer (Phase 2).
 */
class ErasedTxn {
public:
    virtual ~ErasedTxn() = default;
    /// exec_params path: @p params carries the already-type-erased arguments.
    virtual pqxx::result exec_params_erased(const std::string& query, const pqxx::params& params) = 0;
    /// plain exec path.
    virtual pqxx::result exec_erased(const std::string& query) = 0;
};

/**
 * @brief Transparent transaction proxy that records every executed
 *        statement onto the surrounding db.* span as `db.statement`.
 *
 * SAFE BY CONSTRUCTION: repositories use exec_params everywhere, so the
 * recorded text is the QUERY TEMPLATE with $1/$2 placeholders — parameter
 * values (emails, hashes, tokens) never reach the trace. This matches the
 * OTel semantic convention for db.query.text.
 *
 * Repositories receive this proxy as `auto& txn` — only exec / exec_params
 * are part of the contract; reach the underlying transaction via raw() if
 * you genuinely need more.
 */
template <typename TxnT>
class TracingTxn {
public:
    TracingTxn(TxnT& txn, opentelemetry::nostd::shared_ptr<opentelemetry::trace::Span> span)
        : txn_(&txn), span_(std::move(span)) {}

    /// Test-seam constructor: back the proxy with a fake statement executor
    /// instead of a live pqxx transaction (see ErasedTxn above).
    explicit TracingTxn(ErasedTxn& fake) : fake_(&fake) {}

    ~TracingTxn() {
        if (span_ && count_ > 0) {
            span_->SetAttribute("db.statement", truncated_());
            span_->SetAttribute("db.statement_count", static_cast<int64_t>(count_));
        }
    }

    TracingTxn(const TracingTxn&) = delete;
    TracingTxn& operator=(const TracingTxn&) = delete;

    template <typename... Args>
    auto exec_params(const std::string& query, Args&&... args) {
        record_(query);
        if (fake_)
            return fake_->exec_params_erased(query, pqxx::params{std::forward<Args>(args)...});
        // pqxx::exec_params is deprecated since libpqxx 7.10 in favour of
        // exec(query, params). Keep the exec_params name on the proxy — every
        // repository calls it — and translate here in one place.
        return txn_->exec(std::string_view{query}, pqxx::params{std::forward<Args>(args)...});
    }

    auto exec(const std::string& query) {
        record_(query);
        if (fake_)
            return fake_->exec_erased(query);
        return txn_->exec(query);
    }

    /// Escape hatch to the real pqxx transaction. Unavailable (throws) when
    /// the proxy is backed by a test fake — there is no pqxx transaction.
    TxnT& raw() {
        if (!txn_)
            throw std::logic_error("TracingTxn::raw(): no live pqxx transaction behind a test fake");
        return *txn_;
    }

private:
    static constexpr size_t kMaxAttrLen = 2048;

    void record_(const std::string& q) {
        ++count_;
        // Once the buffer is past the truncation limit the first kMaxAttrLen
        // characters — the only ones truncated_() emits — are frozen, so
        // further concatenation would only burn memory. Keep counting.
        if (statements_.size() > kMaxAttrLen)
            return;
        if (!statements_.empty())
            statements_ += "; ";
        statements_ += q;
    }

    std::string truncated_() const {
        if (statements_.size() <= kMaxAttrLen)
            return statements_;
        return statements_.substr(0, kMaxAttrLen) + "…";
    }

    TxnT* txn_ = nullptr;
    ErasedTxn* fake_ = nullptr;
    opentelemetry::nostd::shared_ptr<opentelemetry::trace::Span> span_;
    std::string statements_;
    size_t count_ = 0;
};

}  // namespace detail

}  // namespace Database
