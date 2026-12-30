#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "app/HealthController.hpp"
#include "app/Routes.hpp"
#include "test_helpers.hpp"

using json = nlohmann::json;
using namespace drogon;

// ---------- RootController Tests ----------

class RootEndpointTest : public TestHelpers::CoreBackedTest {
protected:
    Api::RootController controller;

    std::string config_file_name() const override { return "root_test_config.json"; }
};

TEST_F(RootEndpointTest, GetRoot) {
    auto req = TestHelpers::make_request();
    HttpResponsePtr captured;

    controller.getRoot(req, [&](const HttpResponsePtr& resp) { captured = resp; });

    ASSERT_NE(captured, nullptr);
    EXPECT_EQ(captured->statusCode(), k200OK);

    auto body = json::parse(std::string(captured->body()));
    EXPECT_EQ(body["message"], "C++ API Template");
    EXPECT_TRUE(body.contains("version"));
    EXPECT_TRUE(body.contains("endpoints"));
    EXPECT_TRUE(body["endpoints"].is_array());
    // Discovery reports what Drogon registered, preflights left out.
    EXPECT_EQ(body["endpoints"].size(), Api::list_routes().size());
    const auto has = [&](const char* method, const char* path) {
        for (const auto& e : body["endpoints"]) {
            if (e["method"] == method && e["path"] == path)
                return true;
        }
        return false;
    };
    EXPECT_TRUE(has("GET", "/healthz"));
    EXPECT_TRUE(has("POST", "/api/v1/auth/login"));
}
