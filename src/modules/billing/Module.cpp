#include "modules/billing/Module.hpp"

#include "modules/billing/Enabled.hpp"
#include "modules/billing/paypal/PayPalClient.hpp"

namespace Features {

Platform::Feature billing() {
    return {.name = "billing",
            // PayPal calls the webhook itself; the handler verifies the signature.
            .public_paths = "/api/v1/billing/paypal/webhook",
            .routes = "/api/v1/billing/*,/api/v1/admin/billing/*",
            .enabled = &Core::billing_enabled,
            // Throws when billing is enabled without PayPal credentials, so a
            // bad deployment fails at boot and not on the first checkout.
            .initialize = [] { Billing::initialize(); }};
}

}  // namespace Features
