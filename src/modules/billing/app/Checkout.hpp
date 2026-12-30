/**
 * @file Checkout.hpp
 * @brief Buying credits: price a top-up, open the provider order, capture it
 *        when the buyer comes back. No HTTP and no SQL here; refusals are the
 *        error types with_repo_errors() maps.
 *
 * Security invariants:
 *   - topup() computes credits SERVER-SIDE only, from the package's frozen
 *     `credits` or `amount_cents * credits_per_unit / 100` (integer math).
 *     TopupRequest has no credits field, so a caller cannot influence them.
 *   - capture() verifies that the order belongs to the caller before the
 *     provider or the wallet is touched.
 */

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "modules/billing/app/Notices.hpp"
#include "modules/billing/data/BillingStore.hpp"
#include "modules/billing/paypal/PayPalClient.hpp"

namespace Billing {

/// The per-unit rate (credits per 100 cents) and the bounds of one top-up.
struct Limits {
    std::int64_t credits_per_unit{0};
    std::int64_t min_amount_cents{0};
    std::int64_t max_amount_cents{0};
};

/// What the caller asked to buy. Exactly one of package_id / amount must be given.
struct TopupRequest {
    std::optional<std::string> package_id;     // only a non-empty string counts
    bool has_amount{false};                    // amount_cents present and not null
    std::optional<std::int64_t> amount_cents;  // empty when it is not an integer
};

struct OrderSettings {
    std::string currency;
    std::string return_url;
    std::string cancel_url;
};

struct CaptureOutcome {
    bool credited{false};
    std::int64_t balance{0};
    std::string status;
    /// The provider has not settled the money yet; nothing was credited.
    bool pending{false};
    /// Set when the wallet was asked to credit: pass it to after_capture().
    std::optional<CreditResult> settled;
};

/// Effects outside the store.
struct CheckoutPorts {
    /// Used only when the settings row cannot be read.
    std::function<Limits()> configured_limits;
    std::function<PayPalOrder(std::int64_t amount_cents,
                              const std::string& currency,
                              const std::string& reference,
                              const std::string& return_url,
                              const std::string& cancel_url)>
        create_order;
    std::function<PayPalCapture(const std::string& order_id)> capture_order;
};

class Checkout {
public:
    Checkout(BillingStore& store, Notices& notices, CheckoutPorts ports)
        : store_(store), notices_(notices), ports_(std::move(ports)) {}

    /// The admin-editable settings row, or the configured values without it.
    Limits limits();

    /// Creates the provider order, then the `created` payment row.
    PayPalOrder topup(const std::string& user_id, const TopupRequest& request, const OrderSettings& settings);

    CaptureOutcome capture(const std::string& user_id, const std::string& order_id);
    /// E-mails for a settled capture. Call once the response has been sent.
    void after_capture(const CreditResult& result);

private:
    struct Plan {
        std::int64_t amount_cents{0};
        std::int64_t credits_expected{0};
        std::int64_t rate_snapshot{0};
        std::optional<std::string> package_id;
    };

    /// Refuses before any provider order exists. The amount bounds apply to a
    /// package price as well as to a custom amount.
    Plan plan_(const TopupRequest& request);

    BillingStore& store_;
    Notices& notices_;
    CheckoutPorts ports_;
};

}  // namespace Billing
