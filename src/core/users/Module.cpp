#include "core/users/Module.hpp"

#include "core/users/emails/AccountEmailWorker.hpp"
#include "platform/jobs/Dispatcher.hpp"

namespace Features {

namespace {
void register_user_jobs(Jobs::Dispatcher& dispatcher) {
    // Confirm / reset / change-email / invite mail. A throw is retried, then dead-lettered.
    dispatcher.register_handler(Email::AccountEmails::kJobType, [](const nlohmann::json& payload) {
        return Email::AccountEmails::process_job(payload);
    });
}
}  // namespace

Platform::Feature users() {
    return {.name = "users", .register_jobs = &register_user_jobs};
}

}  // namespace Features
