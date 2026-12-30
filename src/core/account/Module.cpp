#include "core/account/Module.hpp"

#include <chrono>

#include <spdlog/spdlog.h>

#include "core/account/data/UsedTokenRepository.hpp"
#include "platform/db/Database.hpp"
#include "platform/tasks/Tasks.hpp"

namespace Features {

namespace {

// Single-use token rows are permanent, so without pruning the table only grows.
void schedule_token_reaper() {
    if (!Tasks::is_initialized() || !Database::is_initialized())
        return;
    Tasks::schedule_recurring("used_tokens_reaper", std::chrono::hours(1), [] {
        if (!Database::is_initialized())
            return;
        try {
            Repositories::UsedTokenRepository{}.delete_expired();
        } catch (const std::exception& e) {
            spdlog::warn("used_tokens reaper failed: {}", e.what());
        }
    });
}

}  // namespace

Platform::Feature account() {
    return {.name = "account",
            // Email-link routes: whoever clicks them has no session.
            .public_paths =
                "/api/v1/account/confirm/*,/api/v1/account/reset-password-request,"
                "/api/v1/account/reset-password/*,/api/v1/account/change-email/*,"
                "/api/v1/account/join-from-invite/*",
            .schedule = &schedule_token_reaper};
}

}  // namespace Features
