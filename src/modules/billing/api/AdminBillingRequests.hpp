/**
 * @file AdminBillingRequests.hpp
 * @brief Requests of the admin billing routes, parsed into values. A failed
 *        check is left in the Errors argument.
 */

#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include <nlohmann/json.hpp>

#include "modules/billing/app/WalletAdjustments.hpp"
#include "modules/billing/data/BillingRepository.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

struct NewPackage {
    std::string title;
    std::int64_t amount_cents{0};
    std::int64_t credits{0};
    bool active{true};
    int sort{0};
};

struct PackagePatch {
    std::optional<std::string> title;
    std::optional<std::int64_t> amount_cents;
    std::optional<std::int64_t> credits;
    std::optional<bool> active;
    std::optional<int> sort;

    bool empty() const { return !title && !amount_cents && !credits && !active && !sort; }
};

struct SettingsUpdate {
    std::int64_t credits_per_unit{0};
    std::int64_t min_amount_cents{0};
    std::int64_t max_amount_cents{0};
};

/// Empty when @p user_id is given and is not a UUID. Empty strings mean "no filter".
std::optional<Repositories::PaymentRepository::Filters> parse_payment_filters(const std::string& status,
                                                                              const std::string& user_id);

/// Throws nlohmann::json::type_error for an "active" or "sort" of the wrong type.
NewPackage parse_new_package(const nlohmann::json& body, Validation::Errors& errors);
PackagePatch parse_package_patch(const nlohmann::json& body, Validation::Errors& errors);
/// A full replace: all three are required.
SettingsUpdate parse_settings(const nlohmann::json& body, Validation::Errors& errors);
Billing::Adjustment parse_adjustment(const nlohmann::json& body, Validation::Errors& errors);
/// "week" when @p period is empty; empty result when it is not day, week or month.
std::optional<std::string> parse_metrics_period(const std::string& period);

}  // namespace Api
