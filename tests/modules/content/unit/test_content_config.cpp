/**
 * @file test_content_config.cpp
 * @brief The content module is off unless the configuration turns it on.
 */

#include <gtest/gtest.h>

#include "platform/config/Config.hpp"
#include "test_helpers.hpp"

TEST(ContentConfigTest, DisabledByDefault) {
    const auto path = TestHelpers::create_temp_config("{}", "content_default_test_config.json");
    Config::initialize(path);
    EXPECT_FALSE(Config::get().get<bool>("content.enabled", "CONTENT_ENABLED", false));
    TestHelpers::reset_all_globals();
    TestHelpers::remove_temp_config(path);
}
