#include "platform/security/Audit.hpp"

#include <spdlog/spdlog.h>

#include "platform/db/Database.hpp"

namespace Security::Audit {

void record(const std::string& actor_id,
            const std::string& action,
            const std::string& target_type,
            const std::string& target_id,
            const json& details) {
    try {
        Database::get().execute_write([&](auto& txn) {
            record_in(txn, actor_id, action, target_type, target_id, details);
            return 0;
        });
    } catch (const std::exception& e) {
        // Don't let the trail break the action — log and move on.
        spdlog::warn("audit: failed to record {} on {}:{} ({})", action, target_type, target_id, e.what());
    }
}

}  // namespace Security::Audit
