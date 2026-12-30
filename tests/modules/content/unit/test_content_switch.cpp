/**
 * @file test_content_switch.cpp
 * @brief CONTENT_ENABLED closes and opens the module's routes.
 */

#include <gtest/gtest.h>

#include "app/Features.hpp"
#include "platform/http/FeatureSwitch.hpp"
#include "test_helpers.hpp"

namespace {

using Api::middleware::disabled_feature;

TEST(ContentSwitchTest, RoutesAreClosedWhileTheModuleIsOff) {
    TestHelpers::ScopedEnv env("CONTENT_ENABLED", "false");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/posts"), "content");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/public/posts/a-slug"), "content");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/admin/uploads"), "content");
    EXPECT_STREQ(disabled_feature(Features::all(), "/posts/a-slug"), "content");
    EXPECT_STREQ(disabled_feature(Features::all(), "/uploads/posts/a.png"), "content");
    // The sitemap stays up: it lists only the site root then.
    EXPECT_EQ(disabled_feature(Features::all(), "/sitemap.xml"), nullptr);
}

TEST(ContentSwitchTest, RoutesAreOpenWhileTheModuleIsOn) {
    const auto path = TestHelpers::create_temp_config("{}", "content_switch_test_config.json");
    Config::initialize(path);
    TestHelpers::ScopedEnv env("CONTENT_ENABLED", "true");
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/posts"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/public/posts/a-slug"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/admin/uploads"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/posts/a-slug"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/uploads/posts/a.png"), nullptr);
    TestHelpers::reset_all_globals();
    TestHelpers::remove_temp_config(path);
}

}  // namespace
