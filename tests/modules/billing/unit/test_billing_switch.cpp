/**
 * @file test_billing_switch.cpp
 * @brief BILLING_ENABLED closes and opens the module's routes.
 */

#include <gtest/gtest.h>

#include "app/Features.hpp"
#include "platform/http/FeatureSwitch.hpp"
#include "test_helpers.hpp"

namespace {

using Api::middleware::disabled_feature;

TEST(BillingSwitchTest, RoutesAreClosedWhileTheModuleIsOff) {
    TestHelpers::ScopedEnv env("BILLING_ENABLED", "false");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/billing/wallet"), "billing");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/billing/paypal/webhook"), "billing");
    EXPECT_STREQ(disabled_feature(Features::all(), "/api/v1/admin/billing/metrics"), "billing");
}

TEST(BillingSwitchTest, RoutesAreOpenWhileTheModuleIsOn) {
    const auto path = TestHelpers::create_temp_config("{}", "billing_switch_test_config.json");
    Config::initialize(path);
    TestHelpers::ScopedEnv env("BILLING_ENABLED", "true");
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/billing/wallet"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/billing/paypal/webhook"), nullptr);
    EXPECT_EQ(disabled_feature(Features::all(), "/api/v1/admin/billing/metrics"), nullptr);
    TestHelpers::reset_all_globals();
    TestHelpers::remove_temp_config(path);
}

}  // namespace
