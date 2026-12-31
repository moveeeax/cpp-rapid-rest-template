/**
 * @file test_feature_switch.cpp
 * @brief Which switched-off feature owns a path.
 */

#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "platform/http/FeatureSwitch.hpp"

namespace {

using Api::middleware::disabled_feature;
using Api::middleware::disabled_features;

const std::vector<Platform::Feature> kFeatures = {
    {.name = "plain", .routes = "/api/v1/plain"},
    {.name = "off", .routes = "/api/v1/off,/api/v1/off/*", .enabled = [] { return false; }},
    {.name = "on", .routes = "/api/v1/on", .enabled = [] { return true; }},
};

TEST(FeatureSwitchTest, OwnsExactAndPrefixRoutesOfASwitchedOffFeature) {
    EXPECT_STREQ(disabled_feature(kFeatures, "/api/v1/off"), "off");
    EXPECT_STREQ(disabled_feature(kFeatures, "/api/v1/off/42/more"), "off");
}

TEST(FeatureSwitchTest, IgnoresCaseLikeTheRouter) {
    EXPECT_STREQ(disabled_feature(kFeatures, "/API/V1/Off"), "off");
}

TEST(FeatureSwitchTest, LeavesEverythingElseAlone) {
    EXPECT_EQ(disabled_feature(kFeatures, "/api/v1/on"), nullptr);
    EXPECT_EQ(disabled_feature(kFeatures, "/api/v1/plain"), nullptr);
    EXPECT_EQ(disabled_feature(kFeatures, "/api/v1/offside"), nullptr);
}

TEST(FeatureSwitchTest, NamesTheSwitchedOffFeatures) {
    EXPECT_EQ(disabled_features(kFeatures), std::vector<std::string>{"off"});
}

}  // namespace
