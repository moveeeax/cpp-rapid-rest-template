/**
 * @file PublicPaths.hpp
 * @brief PayPal calls this itself; the handler verifies PayPal's signature.
 */

#pragma once

namespace PublicRoutes {

inline constexpr const char* kBilling = "/api/v1/billing/paypal/webhook";

}  // namespace PublicRoutes
