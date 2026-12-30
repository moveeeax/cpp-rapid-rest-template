#include "modules/billing/app/WalletAdjustments.hpp"

#include <exception>

#include <spdlog/spdlog.h>

namespace Billing {

CreditResult WalletAdjustments::apply(const std::string& admin_id,
                                      const std::string& user_id,
                                      const Adjustment& adjustment) {
    const auto result = store_.adjust(user_id, adjustment.delta_credits, adjustment.note, admin_id);
    ports_.audit(admin_id,
                 "billing.wallet.adjust",
                 "user",
                 user_id,
                 {{"delta_credits", adjustment.delta_credits}, {"note", adjustment.note}});
    return result;
}

void WalletAdjustments::notify(const std::string& user_id, const Adjustment& adjustment, std::int64_t new_balance) {
    std::optional<Domain::User> user;
    try {
        user = ports_.find_user(user_id);
        if (!user)
            spdlog::warn("billing email: user {} not found for adjustment notice — skipping", user_id);
    } catch (const std::exception& e) {
        spdlog::warn("billing email: failed to load user {} for adjustment notice: {}", user_id, e.what());
        return;
    }
    if (user)
        ports_.send_notice(*user, adjustment.delta_credits, adjustment.note, new_balance);
}

}  // namespace Billing
