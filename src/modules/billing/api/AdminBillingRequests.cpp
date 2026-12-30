#include "modules/billing/api/AdminBillingRequests.hpp"

#include "platform/http/RequestUtils.hpp"

namespace Api {

namespace {

/// A required integer > 0.
void require_positive(Validation::Errors& errors, const nlohmann::json& body, const std::string& field) {
    Validation::require(errors, body, field);
    if (body.contains(field) && !body[field].is_null() &&
        (!body[field].is_number_integer() || body[field].get<std::int64_t>() <= 0))
        errors.add(field, "invalid", field + " must be a positive integer");
}

/// An optional integer > 0; empty when absent, null or refused.
std::optional<std::int64_t> optional_positive(Validation::Errors& errors,
                                              const nlohmann::json& body,
                                              const std::string& field) {
    if (!body.contains(field) || body[field].is_null())
        return std::nullopt;
    if (!body[field].is_number_integer() || body[field].get<std::int64_t>() <= 0) {
        errors.add(field, "invalid", field + " must be a positive integer");
        return std::nullopt;
    }
    return body[field].get<std::int64_t>();
}

}  // namespace

std::optional<Repositories::PaymentRepository::Filters> parse_payment_filters(const std::string& status,
                                                                              const std::string& user_id) {
    Repositories::PaymentRepository::Filters f;
    if (!status.empty())
        f.status = status;
    if (!user_id.empty()) {
        if (!is_valid_uuid(user_id))
            return std::nullopt;
        f.user_id = user_id;
    }
    return f;
}

NewPackage parse_new_package(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "title");
    Validation::string_length(errors, body, "title", 1, 200);
    require_positive(errors, body, "amount_cents");
    require_positive(errors, body, "credits");
    if (errors.any())
        return {};
    NewPackage p;
    p.active = body.value("active", true);
    p.sort = body.value("sort", 0);
    p.title = body["title"].get<std::string>();
    p.amount_cents = body["amount_cents"].get<std::int64_t>();
    p.credits = body["credits"].get<std::int64_t>();
    return p;
}

PackagePatch parse_package_patch(const nlohmann::json& body, Validation::Errors& errors) {
    PackagePatch patch;
    if (body.contains("title") && !body["title"].is_null()) {
        Validation::string_length(errors, body, "title", 1, 200);
        if (!errors.any())
            patch.title = body["title"].get<std::string>();
    }
    patch.amount_cents = optional_positive(errors, body, "amount_cents");
    patch.credits = optional_positive(errors, body, "credits");
    if (body.contains("active") && body["active"].is_boolean())
        patch.active = body["active"].get<bool>();
    if (body.contains("sort") && body["sort"].is_number_integer())
        patch.sort = body["sort"].get<int>();
    return patch;
}

SettingsUpdate parse_settings(const nlohmann::json& body, Validation::Errors& errors) {
    require_positive(errors, body, "credits_per_unit");
    require_positive(errors, body, "min_amount_cents");
    require_positive(errors, body, "max_amount_cents");
    // The cross-field bound only makes sense once every field checked out.
    if (!errors.any() && body["max_amount_cents"].get<std::int64_t>() < body["min_amount_cents"].get<std::int64_t>())
        errors.add("max_amount_cents", "below_min", "max_amount_cents must be >= min_amount_cents");
    if (errors.any())
        return {};
    return {body["credits_per_unit"].get<std::int64_t>(),
            body["min_amount_cents"].get<std::int64_t>(),
            body["max_amount_cents"].get<std::int64_t>()};
}

Billing::Adjustment parse_adjustment(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "delta_credits");
    if (!errors.any() && !body["delta_credits"].is_number_integer())
        errors.add("delta_credits", "not_integer", "delta_credits must be an integer");
    Validation::require(errors, body, "note");
    Validation::string_length(errors, body, "note", 1, 2000);
    if (errors.any())
        return {};
    // notify is optional: anything but a JSON true means no.
    const bool notify = body.contains("notify") && body["notify"].is_boolean() && body["notify"].get<bool>();
    return {body["delta_credits"].get<std::int64_t>(), body["note"].get<std::string>(), notify};
}

std::optional<std::string> parse_metrics_period(const std::string& period) {
    if (period.empty())
        return std::string("week");
    if (period != "day" && period != "week" && period != "month")
        return std::nullopt;
    return period;
}

}  // namespace Api
