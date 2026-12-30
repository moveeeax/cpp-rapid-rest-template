/**
 * @file AuditRepository.hpp
 * @brief Read access to the audit_log table (migration 003). find/list/count
 *        come from CrudBase; list_filtered adds the optional action/actor/
 *        target/date filters the admin audit view needs, all bound as
 *        parameters (no string-built SQL).
 */

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/admin/domain/AuditEntry.hpp"
#include "platform/db/CrudBase.hpp"
#include "platform/db/Database.hpp"

namespace Repositories {

class AuditRepository : public CrudBase<AuditRepository, Domain::AuditEntry, long long> {
public:
    // CrudBase contract.
    static constexpr const char* kTable = "audit_log";
    static constexpr const char* kColumns = "id, actor_id, action, target_type, target_id, details, created_at";
    static constexpr const char* kIdColumn = "id";
    static constexpr const char* kOrderBy = "created_at DESC";

    struct Filters {
        std::optional<std::string> action;
        std::optional<std::string> actor_id;
        std::optional<std::string> target_type;
        std::optional<std::string> from;  // ISO-8601 lower bound (created_at >=)
        std::optional<std::string> to;    // ISO-8601 upper bound (created_at <=)
    };

    struct Page {
        std::vector<Domain::AuditEntry> entries;
        long total{0};
    };

    /// Filtered + paginated newest-first. A nullopt filter is "no constraint"
    /// ($N::type IS NULL short-circuits the clause), so one fixed query covers
    /// every combination without concatenating user input into SQL.
    Page list_filtered(const Filters& f, int limit, int offset);
};

}  // namespace Repositories
