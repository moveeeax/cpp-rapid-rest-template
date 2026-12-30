/**
 * @file test_content_sitemap.cpp
 * @brief The sitemap document.
 */

#include <string>

#include <gtest/gtest.h>

#include "modules/content/app/Sitemap.hpp"

namespace {

TEST(SitemapRenderTest, HasTheRootWithoutAnyPosts) {
    const auto xml = Content::render_sitemap("https://example.com", {});
    EXPECT_NE(xml.find("<loc>https://example.com/</loc>"), std::string::npos) << xml;
    EXPECT_EQ(xml.find("/posts/"), std::string::npos) << xml;
}

TEST(SitemapRenderTest, EscapesAndOmitsAnEmptyLastmod) {
    const auto xml = Content::render_sitemap("https://example.com", {{"a&b", ""}, {"c", "2026-01-02"}});
    EXPECT_NE(xml.find("/posts/a&amp;b</loc><changefreq>"), std::string::npos) << xml;
    EXPECT_NE(xml.find("/posts/c</loc><lastmod>2026-01-02</lastmod>"), std::string::npos) << xml;
}

}  // namespace
