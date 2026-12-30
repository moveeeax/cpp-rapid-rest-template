/**
 * @file WalletAdjustments.hpp
 * @brief An admin's manual credit or debit of a wallet: the write, its audit
 *        row and the optional notice to the user.
 */

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "core/users/domain/User.hpp"
#include "modules/billing/data/BillingStore.hpp"

namespace Billing {

struct Adjustment {
    std::int64_t delta_credits{0};
    std::string note;
    bool notify{false};
};

/// Effects outside the billing store.
struct AdjustmentPorts {
    /// Best-effort: it must not throw.
    std::function<void(const std::string& actor_id,
                       const std::string& action,
                       const std::string& target_type,
                       const std::string& target_id,
                       const nlohmann::json& details)>
        audit;
    std::function<std::optional<Domain::User>(const std::string& user_id)> find_user;
    std::function<void(
        const Domain::User&, std::int64_t delta_credits, const std::string& reason, std::int64_t new_balance)>
        send_notice;
};

class WalletAdjustments {
public:
    WalletAdjustments(BillingStore& store, AdjustmentPorts ports) : store_(store), ports_(std::move(ports)) {}

    /// @p admin_id is the authenticated caller, never a client-supplied value.
    /// Audited only after the write succeeded.
    CreditResult apply(const std::string& admin_id, const std::string& user_id, const Adjustment& adjustment);

    /// The opt-in notice. Call once the response has been sent. A user that
    /// cannot be loaded skips it.
    void notify(const std::string& user_id, const Adjustment& adjustment, std::int64_t new_balance);

private:
    BillingStore& store_;
    AdjustmentPorts ports_;
};

}  // namespace Billing
