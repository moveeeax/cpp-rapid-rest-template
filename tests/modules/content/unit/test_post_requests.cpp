/**
 * @file test_post_requests.cpp
 * @brief Parsing of the post routes' request bodies.
 */

#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "modules/content/api/PostRequests.hpp"

namespace {

using json = nlohmann::json;

std::string first_error(const json& body) {
    Api::Validation::Errors errors;
    Api::parse_new_post(body, errors);
    return errors.any() ? errors.items().front().field + ":" + errors.items().front().code : "";
}

TEST(PostRequestsTest, OmittedAndNullOptionalsTakeTheDefaults) {
    Api::Validation::Errors errors;
    const auto in = Api::parse_new_post({{"slug", "a-1"}, {"title", "T"}, {"status", nullptr}}, errors);
    ASSERT_FALSE(errors.any());
    EXPECT_EQ(in.status, "draft");
    EXPECT_EQ(in.summary, "");
    EXPECT_TRUE(in.tags.empty());
}

TEST(PostRequestsTest, TagsAreTrimmedAndBlanksDropped) {
    Api::Validation::Errors errors;
    const json body = {{"slug", "a"}, {"title", "T"}, {"tags", {" k8s ", "  ", "cpp"}}};
    const auto in = Api::parse_new_post(body, errors);
    ASSERT_FALSE(errors.any());
    EXPECT_EQ(in.tags, (std::vector<std::string>{"k8s", "cpp"}));
}

TEST(PostRequestsTest, RejectsBadFields) {
    EXPECT_EQ(first_error({{"title", "T"}}), "slug:missing");
    EXPECT_EQ(first_error({{"slug", "-lead"}, {"title", "T"}}), "slug:invalid");
    EXPECT_EQ(first_error({{"slug", "a"}, {"title", 5}}), "title:not_string");
    EXPECT_EQ(first_error({{"slug", "a"}, {"title", "T"}, {"tags", "k8s"}}), "tags:not_array");
    EXPECT_EQ(first_error({{"slug", "a"}, {"title", "T"}, {"tags", {"a,b"}}}), "tags:invalid");
}

TEST(PostRequestsTest, APatchCarriesOnlyWhatIsPresent) {
    Api::Validation::Errors errors;
    const auto patch = Api::parse_post_patch({{"title", "T"}, {"summary", nullptr}}, errors);
    ASSERT_FALSE(errors.any());
    EXPECT_EQ(patch.title, "T");
    EXPECT_FALSE(patch.summary.has_value());
    EXPECT_FALSE(patch.status.has_value());
    EXPECT_FALSE(patch.tags.has_value());
}

}  // namespace
