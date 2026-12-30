/**
 * @file test_money.cpp
 * @brief Billing::mul_div: the cents and credits conversion.
 */

#include <cstdint>
#include <limits>

#include <gtest/gtest.h>

#include "modules/billing/domain/Money.hpp"

namespace {

using Billing::mul_div;

constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();

TEST(MoneyTest, TruncatesLikeIntegerDivision) {
    EXPECT_EQ(mul_div(999, 1, 100), 9);
    EXPECT_EQ(mul_div(500, 200, 100), 1000);
    EXPECT_EQ(mul_div(-999, 1, 100), -9);
}

TEST(MoneyTest, KeepsAProductWiderThan64Bits) {
    // A half refund of a payment worth 10^12 credits: the product is 5 * 10^21.
    EXPECT_EQ(mul_div(1'000'000'000'000, 5'000'000'000, 10'000'000'000), 500'000'000'000);
    EXPECT_EQ(mul_div(kMax, 100, 100), kMax);
}

TEST(MoneyTest, ReportsAResultThatDoesNotFit) {
    EXPECT_FALSE(mul_div(kMax, 101, 100).has_value());
    EXPECT_FALSE(mul_div(-kMax, 101, 100).has_value());
}

}  // namespace
