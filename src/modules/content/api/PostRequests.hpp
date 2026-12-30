/**
 * @file PostRequests.hpp
 * @brief Request bodies and query strings of the post routes, parsed into the
 *        values the use cases take. A failed check is left in the Errors
 *        argument.
 */

#pragma once

#include <drogon/HttpRequest.h>

#include <nlohmann/json.hpp>

#include "modules/content/app/PostService.hpp"
#include "modules/content/data/PostStore.hpp"
#include "platform/http/Validation.hpp"

namespace Api {

struct PublicListQuery {
    Repositories::PublicListFilter filter;
    int limit{10};
    int offset{0};
    bool with_facets{false};
};

/// Slug and title are required; omitted optionals take their defaults.
Repositories::PostInput parse_new_post(const nlohmann::json& body, Validation::Errors& errors);
/// Nothing is required. An absent key and an explicit null both mean "keep".
Content::PostPatch parse_post_patch(const nlohmann::json& body, Validation::Errors& errors);
Repositories::AdminListFilter parse_admin_list(const drogon::HttpRequestPtr& req);
PublicListQuery parse_public_list(const drogon::HttpRequestPtr& req);

}  // namespace Api
