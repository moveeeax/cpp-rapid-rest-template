/**
 * @file ConfigChecks.cpp
 * @brief What the binary refuses, or warns about, before it starts.
 */

#include <stdexcept>
#include <string>
#include <unordered_set>

#include <spdlog/spdlog.h>

#include "app/Core.hpp"
#include "platform/utils/Strings.hpp"

namespace Core {

void check_password_value(const std::string& password) {
    static const std::unordered_set<std::string> kWeak = {
        "", "postgres", "password", "changeme", "admin", "root", "123456"};
    if (kWeak.count(password) == 0)
        return;

    const bool require_secure = Utils::Strings::env_flag_true("DATABASE_REQUIRE_SECURE_PASSWORD");
    const std::string msg =
        "Database password is empty or matches a known-weak default — set DATABASE_PASSWORD "
        "to a strong secret. Set DATABASE_REQUIRE_SECURE_PASSWORD=true to make this fatal.";
    if (require_secure) {
        spdlog::critical(msg);
        throw std::runtime_error("insecure database password rejected by DATABASE_REQUIRE_SECURE_PASSWORD");
    }
    spdlog::warn(msg);
}

void check_password_safety(const std::string& url) {
    if (!(url.starts_with("postgresql://") || url.starts_with("postgres://")))
        return;
    auto scheme_end = url.find("://");
    auto authority_end = url.find('@', scheme_end);
    if (authority_end == std::string::npos)
        return;
    auto userinfo = url.substr(scheme_end + 3, authority_end - scheme_end - 3);
    auto colon = userinfo.find(':');
    std::string password = (colon == std::string::npos) ? "" : userinfo.substr(colon + 1);
    check_password_value(password);
}

// Boot-time config sanity. A 12-factor app reads everything from env, so a
// single typo can silently flip a security control. Fail loud on combinations
// that are almost always mistakes in production.
void Application::validate_config(Config::AppConfig& cfg) {
    const std::string env = cfg.get<std::string>("app.env", "APP_ENV", "development");
    const bool is_prod = (env == "production" || env == "prod");
    const std::string auth_mode = cfg.get<std::string>("auth.mode", "AUTH_MODE", "none");

    if (is_prod && auth_mode == "none") {
        throw std::runtime_error(
            "Config validation: auth.mode=none with APP_ENV=" + env +
            " — refusing to start a production service with every endpoint public. "
            "Set AUTH_MODE=jwt (or bearer), or set APP_ENV=development if this is genuinely intended.");
    }
    if (is_prod && auth_mode == "jwt") {
        const bool secure = cfg.get<bool>("auth.cookies.secure", "AUTH_COOKIE_SECURE", true);
        if (!secure)
            spdlog::warn(
                "Config validation: auth.cookies.secure=false in production — __Host- cookies are "
                "dropped and session cookies would travel over plaintext. Set AUTH_COOKIE_SECURE=true.");
    }
    // Production-safety checks the BINARY enforces regardless of which config
    // profile / env produced the values — so the Helm deploy path can't quietly
    // bypass them the way it bypasses prod-check / env-check (they only
    // run against config.production.json, never the gitignored values-prod.yaml).
    if (is_prod) {
        if (!cfg.get<bool>("rate_limit.enabled", "RATE_LIMIT_ENABLED", false))
            spdlog::warn(
                "Config validation: rate_limit.enabled=false in production — /api/auth/login is "
                "unthrottled (brute-force exposure). Set RATE_LIMIT_ENABLED=true.");
        else if (cfg.get<bool>("rate_limit.fail_open", "RATE_LIMIT_FAIL_OPEN", true))
            spdlog::warn(
                "Config validation: rate_limit.fail_open=true in production — a Redis outage "
                "silently disables the limiter. Set RATE_LIMIT_FAIL_OPEN=false.");
        if (cfg.get<bool>("docs.enabled", "DOCS_ENABLED", false))
            spdlog::warn(
                "Config validation: docs.enabled=true in production — the API docs UI is publicly "
                "exposed. Set DOCS_ENABLED=false.");
        // CSRF defense-in-depth when cookie auth is on (mutations otherwise lean
        // on SameSite=Lax alone).
        if (auth_mode == "jwt" && cfg.get<bool>("auth.cookies.enabled", "AUTH_COOKIES_ENABLED", false) &&
            !cfg.get<bool>("security.csrf.enabled", "SECURITY_CSRF_ENABLED", false))
            spdlog::warn(
                "Config validation: cookie auth enabled but security.csrf.enabled=false in "
                "production — mutations rely on SameSite=Lax only. Set SECURITY_CSRF_ENABLED=true.");
    }
    spdlog::info("Config validated (env={}, auth_mode={})", env, auth_mode);
}

}  // namespace Core
