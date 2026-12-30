/**
 * @file test_billing_e2e.cpp
 * @brief The module switch over real HTTP: billing is off in this binary.
 */

#include <algorithm>

#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "e2e/e2e_server.hpp"

using namespace drogon;
using namespace E2E;

namespace {

TEST(HttpE2E, ASwitchedOffModuleAnswers404) {
    REQUIRE_E2E_ENV();
    const auto session = register_and_login("e2e-switch@example.com", "e2e-Password-123!");
    for (const char* path : {"/api/v1/billing/wallet", "/API/V1/Billing/Wallet"}) {
        auto req = HttpRequest::newHttpRequest();
        req->setPath(path);
        attach_session(req, session);
        auto resp = send(req);
        ASSERT_EQ(resp->statusCode(), k404NotFound) << path << " " << resp->getBody();
        EXPECT_FALSE(resp->getHeader("x-request-id").empty());
    }
}

TEST(HttpE2E, FeaturesNameTheSwitchedOffModuleWithoutASession) {
    REQUIRE_E2E_ENV();
    auto req = HttpRequest::newHttpRequest();
    req->setPath("/api/v1/features");
    auto resp = send(req);
    ASSERT_EQ(resp->statusCode(), k200OK) << resp->getBody();
    expect_matches_schema(resp, "GET", "/api/v1/features");
    const auto disabled = body_of(resp)["data"]["disabled"];
    EXPECT_NE(std::find(disabled.begin(), disabled.end(), "billing"), disabled.end()) << disabled.dump();
}

}  // namespace
