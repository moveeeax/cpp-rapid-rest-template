/**
 * @file test_content_e2e.cpp
 * @brief The content routes over real HTTP, in the shared e2e binary.
 */

#include <cstdlib>
#include <string>

#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "core/users/domain/Role.hpp"
#include "e2e/e2e_server.hpp"
#include "platform/security/Jwt.hpp"
#include "platform/utils/Time.hpp"

using json = nlohmann::json;
using namespace drogon;
using namespace E2E;

namespace {

/// The module is off by default; the server reads the environment over its config.
const bool kContentOn = setenv("CONTENT_ENABLED", "true", /*overwrite=*/1) == 0;

TEST(HttpE2E, PostMarkdownServedOverWire) {
    REQUIRE_E2E_ENV();
    const auto now = Utils::Time::now_epoch_seconds();
    json admin_claims = {{"sub", "e2e-content-admin"},
                         {"iat", now},
                         {"exp", now + 600},
                         {"permissions", Domain::Permission::kAdminister}};
    const auto admin_jwt = Security::Auth::issue_hs256_jwt(admin_claims, kSecret);

    auto create = json_post("/api/v1/posts",
                            {{"slug", "e2e-markdown-post"},
                             {"title", "E2E Markdown Post"},
                             {"body", "Hello from the wire."},
                             {"status", "published"}});
    create->addHeader("Authorization", "Bearer " + admin_jwt);
    auto create_resp = send(create);
    ASSERT_EQ(create_resp->statusCode(), k201Created) << create_resp->getBody();
    expect_matches_schema(create_resp, "POST", "/api/v1/posts");

    auto req = HttpRequest::newHttpRequest();
    req->setPath("/posts/e2e-markdown-post");
    auto resp = send(req);
    ASSERT_EQ(resp->statusCode(), k200OK) << resp->getBody();
    EXPECT_NE(resp->getHeader("content-type").find("text/markdown"), std::string::npos)
        << resp->getHeader("content-type");
    const std::string body(resp->getBody());
    EXPECT_EQ(body.rfind("# ", 0), 0u) << body;  // starts with "# "
}

TEST(HttpE2E, SitemapListsPublishedPost) {
    REQUIRE_E2E_ENV();
    const auto now = Utils::Time::now_epoch_seconds();
    json admin_claims = {{"sub", "e2e-content-admin-2"},
                         {"iat", now},
                         {"exp", now + 600},
                         {"permissions", Domain::Permission::kAdminister}};
    const auto admin_jwt = Security::Auth::issue_hs256_jwt(admin_claims, kSecret);

    auto create = json_post(
        "/api/v1/posts",
        {{"slug", "e2e-sitemap-post"}, {"title", "E2E Sitemap Post"}, {"body", "Body."}, {"status", "published"}});
    create->addHeader("Authorization", "Bearer " + admin_jwt);
    auto create_resp = send(create);
    ASSERT_EQ(create_resp->statusCode(), k201Created);
    expect_matches_schema(create_resp, "POST", "/api/v1/posts");

    auto req = HttpRequest::newHttpRequest();
    req->setPath("/sitemap.xml");
    auto resp = send(req);
    ASSERT_EQ(resp->statusCode(), k200OK) << resp->getBody();
    EXPECT_NE(resp->getHeader("content-type").find("application/xml"), std::string::npos)
        << resp->getHeader("content-type");
    const std::string body(resp->getBody());
    EXPECT_NE(body.find("/posts/e2e-sitemap-post</loc>"), std::string::npos) << body;
}

}  // namespace
