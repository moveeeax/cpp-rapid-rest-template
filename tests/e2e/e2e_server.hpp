/**
 * @file e2e_server.hpp
 * @brief Request helpers shared by every suite of the e2e binary. The server
 *        they talk to is started by test_http_e2e.cpp.
 */

#pragma once

#include <string>

#include <drogon/HttpClient.h>
#include <drogon/drogon.h>
#include <gtest/gtest.h>
#include <trantor/net/EventLoopThread.h>

#include <nlohmann/json.hpp>

#include "openapi_check.hpp"
#include "platform/security/Auth.hpp"

namespace E2E {

using json = nlohmann::json;
using namespace drogon;

inline constexpr const char* kSecret = "e2e-test-jwt-secret-0123456789-abcdef";  // >=32 chars (Auth boot guard)
inline constexpr uint16_t kPort = 18098;

inline bool g_env_ok = false;

inline std::string base_url() {
    return "http://127.0.0.1:" + std::to_string(kPort);
}

/**
 * Dedicated event loop for every HttpClient in this binary.
 *
 * newHttpClient(url) with no explicit loop falls back to app().getLoop() — a
 * lazily constructed static EventLoop that binds to whichever thread touches
 * it first. That races the server thread's app().run(): if the main thread
 * (client) constructs it first, run() aborts with trantor's "It is forbidden
 * to run loop on threads other than event-loop thread" FATAL. Keeping clients
 * on a private loop means the main thread never touches the app loop at all.
 */
inline trantor::EventLoop* client_loop() {
    static trantor::EventLoopThread th("e2eClient");
    static const bool started = (th.run(), true);
    (void)started;
    return th.getLoop();
}

#define REQUIRE_E2E_ENV() \
    if (!g_env_ok)        \
    GTEST_SKIP() << "Postgres/Redis sidecars unavailable — e2e server not started"

// ---------------------------------------------------------------------------
// Small sync-request helpers.
// ---------------------------------------------------------------------------

inline HttpResponsePtr send(const HttpRequestPtr& req) {
    auto client = HttpClient::newHttpClient(base_url(), client_loop());
    auto [ok, resp] = client->sendRequest(req, /*timeout=*/5.0);
    EXPECT_EQ(ok, ReqResult::Ok) << "transport error talking to e2e server";
    EXPECT_NE(resp, nullptr);
    return resp;
}

inline HttpRequestPtr json_post(const std::string& path, const json& body) {
    auto req = HttpRequest::newHttpRequest();
    req->setMethod(Post);
    req->setPath(path);
    req->setBody(body.dump());
    req->setContentTypeCode(CT_APPLICATION_JSON);
    return req;
}

inline json body_of(const HttpResponsePtr& resp) {
    return json::parse(std::string(resp->getBody()));
}

/**
 * Validate a real response body against the schema docs/openapi.yaml declares
 * for (method, spec path template, ACTUAL status). Thin adapter over
 * OpenApiCheck::expect_matches_schema — see tests/e2e/openapi_check.hpp for
 * the supported schema subset and the explicit-SKIP discipline.
 */
inline void expect_matches_schema(const HttpResponsePtr& resp,
                                  const std::string& method,
                                  const std::string& spec_path) {
    ASSERT_NE(resp, nullptr);
    OpenApiCheck::expect_matches_schema(
        std::string(resp->getBody()), method, spec_path, static_cast<int>(resp->statusCode()));
}

struct SessionCookies {
    std::string access;
    std::string refresh;
};

inline SessionCookies cookies_of(const HttpResponsePtr& resp) {
    SessionCookies out;
    for (const auto& [name, c] : resp->getCookies()) {
        if (name.find("access") != std::string::npos)
            out.access = c.value();
        else if (name.find("refresh") != std::string::npos)
            out.refresh = c.value();
    }
    return out;
}

inline void attach_session(const HttpRequestPtr& req, const SessionCookies& sc) {
    const auto& cookie_cfg = Security::Auth::get().config().cookies;
    if (!sc.access.empty())
        req->addCookie(cookie_cfg.access_name, sc.access);
    if (!sc.refresh.empty())
        req->addCookie(cookie_cfg.refresh_name, sc.refresh);
}

inline SessionCookies register_and_login(const std::string& email, const std::string& password) {
    auto reg = send(json_post("/api/v1/auth/register", {{"email", email}, {"password", password}}));
    EXPECT_EQ(reg->statusCode(), k201Created) << reg->getBody();
    expect_matches_schema(reg, "POST", "/api/v1/auth/register");
    auto login = send(json_post("/api/v1/auth/login", {{"email", email}, {"password", password}}));
    EXPECT_EQ(login->statusCode(), k200OK) << login->getBody();
    expect_matches_schema(login, "POST", "/api/v1/auth/login");
    return cookies_of(login);
}

}  // namespace E2E
