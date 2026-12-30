#include "modules/billing/api/BillingRequests.hpp"

#include <cstdint>

namespace Api {

Billing::TopupRequest parse_topup(const nlohmann::json& body) {
    Billing::TopupRequest request;
    if (body.contains("package_id") && body["package_id"].is_string()) {
        const auto id = body["package_id"].get<std::string>();
        if (!id.empty())
            request.package_id = id;
    }
    request.has_amount = body.contains("amount_cents") && !body["amount_cents"].is_null();
    if (request.has_amount && body["amount_cents"].is_number_integer())
        request.amount_cents = body["amount_cents"].get<std::int64_t>();
    return request;
}

std::string parse_capture_order_id(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "order_id");
    if (!errors.any() && !body["order_id"].is_string())
        errors.add("order_id", "not_string", "order_id must be a string");
    return errors.any() ? std::string{} : body["order_id"].get<std::string>();
}

std::map<std::string, std::string> collect_paypal_headers(const drogon::HttpRequestPtr& req) {
    std::map<std::string, std::string> h;
    auto add = [&](const char* name) {
        std::string v = req->getHeader(name);
        if (!v.empty())
            h[name] = v;
    };
    add("Paypal-Auth-Algo");
    add("Paypal-Cert-Url");
    add("Paypal-Transmission-Id");
    add("Paypal-Transmission-Sig");
    add("Paypal-Transmission-Time");
    return h;
}

}  // namespace Api
