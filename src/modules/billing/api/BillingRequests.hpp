/**
 * @file BillingRequests.hpp
 * @brief Requests of the user-facing billing routes, parsed into the values the
 *        use cases take. A failed check is left in the Errors argument.
 */

#pragma once

#include <map>
#include <string>

#include <drogon/HttpRequest.h>

#include <nlohmann/json.hpp>

#include "modules/billing/app/Checkout.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

/// Reads package_id and amount_cents and nothing else, so a "credits" field in
/// the body has no effect. The checks on them are Checkout's.
Billing::TopupRequest parse_topup(const nlohmann::json& body);

std::string parse_capture_order_id(const nlohmann::json& body, Validation::Errors& errors);

/// The paypal-* headers verify_webhook_signature reads; absent ones are left out.
std::map<std::string, std::string> collect_paypal_headers(const drogon::HttpRequestPtr& req);

}  // namespace Api
