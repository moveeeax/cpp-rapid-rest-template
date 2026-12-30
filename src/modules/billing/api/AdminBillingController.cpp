/**
 * @file AdminBillingController.cpp
 * @brief Bodies for src/modules/billing/api/AdminBillingController.hpp — compiled once into
 *        app_core. Contract and money-critical notes are documented on the
 *        declarations in the header.
 */

#include "modules/billing/api/AdminBillingController.hpp"

#include <cstdint>
#include <utility>

#include <nlohmann/json.hpp>

#include "core/users/data/UserRepository.hpp"
#include "modules/billing/Enabled.hpp"
#include "modules/billing/api/AdminBillingRequests.hpp"
#include "modules/billing/data/BillingMetricsRepository.hpp"
#include "modules/billing/data/BillingRepository.hpp"
#include "modules/billing/domain/Billing.hpp"
#include "modules/billing/emails/BillingEmails.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/RequestUtils.hpp"
#include "platform/http/Validation.hpp"
#include "platform/security/Audit.hpp"
#include "platform/security/Auth.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

using json = nlohmann::json;

void AdminBillingController::listPayments(const HttpRequestPtr& req,
                                          std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    const auto page = parse_page_params(req, /*default_limit=*/50, /*max_limit=*/200);

    const auto filters = parse_payment_filters(req->getParameter("status"), req->getParameter("user_id"));
    if (!filters) {
        callback(ErrorResponse::bad_request("invalid_user_id", "user_id filter is not a valid UUID"));
        return;
    }

    with_repo_errors(callback, "admin billing listPayments", [&] {
        Repositories::PaymentRepository repo;
        auto result = repo.list_filtered(*filters, page.limit, page.offset);
        callback(Response::paginated(to_json_array(result.entries), result.total, page.limit, page.offset));
    });
}

void AdminBillingController::listPackages(const HttpRequestPtr& req,
                                          std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    with_repo_errors(callback, "admin billing listPackages", [&] {
        Repositories::PackageRepository repo;
        // CrudBase::list defaults to LIMIT 100; the catalogue is small but
        // pass a high cap so it isn't silently truncated — same reasoning
        // as AdminController::listRoles.
        callback(Response::list(to_json_array(repo.list(1000))));
    });
}

void AdminBillingController::createPackage(const HttpRequestPtr& req,
                                           std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;

    Validation::Errors errs;
    const auto request = parse_new_package(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }

    with_repo_errors(callback, "admin billing createPackage", [&] {
        Repositories::PackageRepository repo;
        auto created = repo.create(request.title, request.amount_cents, request.credits, request.active, request.sort);
        Security::Audit::record(actor_of(req),
                                "billing.package.create",
                                "billing_package",
                                created.id,
                                {{"title", created.title}, {"amount_cents", created.amount_cents}});
        callback(Response::created({{"data", json(created)}}));
    });
}

void AdminBillingController::updatePackage(const HttpRequestPtr& req,
                                           std::function<void(const HttpResponsePtr&)>&& callback,
                                           const std::string& id) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;

    Validation::Errors errs;
    const auto patch = parse_package_patch(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    if (patch.empty()) {
        callback(ErrorResponse::bad_request("empty_patch",
                                            "Provide at least one of title / amount_cents / credits / active / sort"));
        return;
    }

    with_repo_errors(callback, "admin billing updatePackage", [&] {
        Repositories::PackageRepository repo;
        auto updated = repo.update(id, patch.title, patch.amount_cents, patch.credits, patch.active, patch.sort);
        Security::Audit::record(actor_of(req), "billing.package.update", "billing_package", id);
        callback(Response::ok({{"data", json(updated)}}));
    });
}

void AdminBillingController::deletePackage(const HttpRequestPtr& req,
                                           std::function<void(const HttpResponsePtr&)>&& callback,
                                           const std::string& id) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    with_repo_errors(callback, "admin billing deletePackage", [&] {
        Repositories::PackageRepository repo;
        repo.remove(id);  // throws PackageNotFound -> 404
        Security::Audit::record(actor_of(req), "billing.package.delete", "billing_package", id);
        callback(Response::ok({{"message", "Package deleted"}}));
    });
}

void AdminBillingController::getSettings(const HttpRequestPtr& req,
                                         std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    with_repo_errors(callback, "admin billing getSettings", [&] {
        Repositories::BillingSettingsRepository repo;
        auto s = repo.get();
        callback(Response::ok({{"data", json(s)}}));
    });
}

void AdminBillingController::updateSettings(const HttpRequestPtr& req,
                                            std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;

    Validation::Errors errs;
    const auto request = parse_settings(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }

    with_repo_errors(callback, "admin billing updateSettings", [&] {
        Repositories::BillingSettingsRepository repo;
        auto updated = repo.update(request.credits_per_unit, request.min_amount_cents, request.max_amount_cents);
        Security::Audit::record(actor_of(req),
                                "billing.settings.update",
                                "billing_settings",
                                "1",
                                {{"credits_per_unit", request.credits_per_unit},
                                 {"min_amount_cents", request.min_amount_cents},
                                 {"max_amount_cents", request.max_amount_cents}});
        callback(Response::ok({{"data", json(updated)}}));
    });
}

void AdminBillingController::adjustWallet(const HttpRequestPtr& req,
                                          std::function<void(const HttpResponsePtr&)>&& callback,
                                          const std::string& id) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;

    Validation::Errors errs;
    const auto adjustment = parse_adjustment(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    const std::string admin_id = actor_of(req);

    auto adjustments = adjustments_();
    // Set only when notify was requested and the adjust and audit writes
    // already succeeded; every earlier error path leaves it unset.
    std::optional<std::int64_t> notify_balance;

    with_repo_errors(
        callback,
        "admin billing adjustWallet",
        [&] {
            const auto result = adjustments.apply(admin_id, id, adjustment);
            callback(Response::ok({{"data", {{"balance", result.balance}, {"credited", result.credited}}}}));
            if (adjustment.notify)
                notify_balance = result.balance;
        },
        [&] {
            if (notify_balance)
                adjustments.notify(id, adjustment, *notify_balance);
        });
}

void AdminBillingController::metrics(const HttpRequestPtr& req,
                                     std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_billing_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);

    // ?period=day|week|month, default week; anything else -> 400. Checked
    // against a fixed allow-list BEFORE it ever reaches
    // MetricsWindow::for_period / SQL, same discipline as every other
    // client-supplied enum in this controller (e.g. listPayments' ?status=).
    const auto period = parse_metrics_period(req->getParameter("period"));
    if (!period) {
        callback(ErrorResponse::bad_request("invalid_period", "period must be one of: day, week, month"));
        return;
    }

    with_repo_errors(callback, "admin billing metrics", [&] {
        // Current rate, same source Billing::Checkout::limits() uses
        // for a live top-up — see BillingMetricsRepository.hpp's file doc
        // comment for why the repository itself doesn't read billing_settings.
        Repositories::BillingSettingsRepository settings_repo;
        const auto settings = settings_repo.get();

        Repositories::BillingMetricsRepository repo;
        const auto w = Repositories::MetricsWindow::for_period(*period);
        auto m = repo.get(w, settings.credits_per_unit);

        json series = json::array();
        for (const auto& pt : m.series)
            series.push_back({{"bucket_start", pt.bucket_start},
                              {"revenue_cents", pt.revenue_cents},
                              {"payments_count", pt.payments_count}});

        json top_packages = json::array();
        for (const auto& tp : m.top_packages)
            top_packages.push_back({{"package_id", tp.package_id},
                                    {"title", tp.title},
                                    {"revenue_cents", tp.revenue_cents},
                                    {"payments_count", tp.payments_count}});

        json top_users = json::array();
        for (const auto& tu : m.top_users)
            top_users.push_back({{"user_id", tu.user_id},
                                 {"email", tu.email},
                                 {"topup_credits", tu.topup_credits},
                                 {"revenue_cents", tu.revenue_cents}});

        json conversion = {
            {"created", m.conversion_created}, {"captured", m.conversion_captured}, {"rate", m.conversion_rate}};

        json data = {{"period", *period},
                     {"revenue_cents", m.revenue_cents},
                     {"payments_count", m.payments_count},
                     {"avg_payment_cents", m.avg_payment_cents},
                     {"conversion", conversion},
                     {"refunds_cents", m.refunds_cents},
                     {"refunds_count", m.refunds_count},
                     {"outstanding_credits", m.outstanding_credits},
                     {"outstanding_value_cents", m.outstanding_value_cents},
                     {"series", series},
                     {"top_packages", top_packages},
                     {"top_users", top_users}};

        callback(Response::ok({{"data", data}}));
    });
}

bool AdminBillingController::require_billing_enabled(const std::function<void(const HttpResponsePtr&)>& callback) {
    if (Core::billing_enabled())
        return true;
    callback(ErrorResponse::not_found("billing"));
    return false;
}

std::string AdminBillingController::actor_of(const HttpRequestPtr& req) {
    auto p = Security::Auth::principal_of(req);
    return p ? p->subject : std::string{};
}

Billing::WalletAdjustments AdminBillingController::adjustments_() {
    Billing::AdjustmentPorts ports;
    ports.audit = [](const std::string& actor_id,
                     const std::string& action,
                     const std::string& target_type,
                     const std::string& target_id,
                     const json& details) {
        Security::Audit::record(actor_id, action, target_type, target_id, details);
    };
    ports.find_user = [](const std::string& user_id) { return Repositories::UserRepository{}.find(user_id); };
    ports.send_notice = &Email::BillingEmails::adjustment;
    return Billing::WalletAdjustments(store_, std::move(ports));
}

}  // namespace Api
