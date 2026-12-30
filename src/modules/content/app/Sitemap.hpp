/**
 * @file Sitemap.hpp
 * @brief The sitemap document: the site root and one entry per published post.
 */

#pragma once

#include <string>
#include <vector>

#include "modules/content/data/PostStore.hpp"

namespace Content {

/// @p base_url is the site origin without a trailing slash.
std::string render_sitemap(const std::string& base_url,
                           const std::vector<Repositories::PostStore::SitemapEntry>& entries);

}  // namespace Content
