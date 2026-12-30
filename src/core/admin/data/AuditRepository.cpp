#include "core/admin/data/AuditRepository.hpp"

#include "platform/db/Database.hpp"

namespace Repositories {

AuditRepository::Page AuditRepository::list_filtered(const Filters& f, int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        const std::string where =
            " WHERE ($1::text IS NULL OR action = $1)"
            "   AND ($2::text IS NULL OR actor_id = $2)"
            "   AND ($3::text IS NULL OR target_type = $3)"
            "   AND ($4::timestamptz IS NULL OR created_at >= $4::timestamptz)"
            "   AND ($5::timestamptz IS NULL OR created_at <= $5::timestamptz)";

        auto rows = txn.exec_params(
            "SELECT id, actor_id, action, target_type, target_id, details, created_at "
            "FROM audit_log" +
                where + " ORDER BY created_at DESC, id DESC LIMIT $6 OFFSET $7",
            f.action,
            f.actor_id,
            f.target_type,
            f.from,
            f.to,
            limit,
            offset);
        Page p;
        p.entries.reserve(rows.size());
        for (const auto& r : rows)
            p.entries.push_back(Domain::AuditEntry::from_row(r));

        auto cnt = txn.exec_params(
            "SELECT COUNT(*) FROM audit_log" + where, f.action, f.actor_id, f.target_type, f.from, f.to);
        p.total = cnt.at(0).at(0).template as<long>();
        return p;
    });
}

}  // namespace Repositories
