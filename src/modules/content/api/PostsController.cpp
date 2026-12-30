/**
 * @file PostsController.cpp
 * @brief Bodies for src/modules/content/api/PostsController.hpp — compiled once into
 *        app_core. The module gate is documented on the declarations in the
 *        header; the rules live in app/PostService.
 */

#include "modules/content/api/PostsController.hpp"

#include <utility>

#include <nlohmann/json.hpp>

#include "modules/content/Enabled.hpp"
#include "modules/content/api/PostRequests.hpp"
#include "modules/content/app/PostService.hpp"
#include "modules/content/data/PostRepository.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/RequestUtils.hpp"
#include "platform/http/Validation.hpp"
#include "platform/security/Auth.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

namespace {

Content::PostService post_service(Repositories::PostStore& store) {
    return Content::PostService(store, [] { return std::string(Security::Auth::get().config().jwt_secret); });
}

json facet_array(const std::vector<Repositories::PostStore::FacetRow>& rows) {
    json out = json::array();
    for (const auto& row : rows)
        out.push_back({{"name", row.name}, {"count", row.count}});
    return out;
}

json adjacent_json(const std::optional<Repositories::PostStore::AdjacentRef>& ref) {
    return ref ? json{{"slug", ref->slug}, {"title", ref->title}} : json(nullptr);
}

}  // namespace

void PostsController::listPosts(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    const auto page = parse_page_params(req, /*default_limit=*/50, /*max_limit=*/200);
    const auto filter = parse_admin_list(req);
    with_repo_errors(callback, "listPosts", [&] {
        Repositories::PostRepository repo;
        const auto result = post_service(repo).list(filter, page.limit, page.offset);
        json data = result.items;
        callback(Response::paginated(data, result.total, page.limit, page.offset));
    });
}

void PostsController::createPost(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Validation::Errors errs;
    const auto input = parse_new_post(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "createPost", [&] {
        Repositories::PostRepository repo;
        const auto created = post_service(repo).create(input);
        callback(Response::created({{"data", json(created)}}));
    });
}

void PostsController::getPost(const HttpRequestPtr& req,
                              std::function<void(const HttpResponsePtr&)>&& callback,
                              const std::string& id) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    with_repo_errors(callback, "getPost", [&] {
        Repositories::PostRepository repo;
        const auto post = post_service(repo).get(id);
        callback(Response::ok({{"data", json(post)}}));
    });
}

void PostsController::updatePost(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    json body;
    if (!Validation::parse_body(req, body, callback))
        return;
    Repositories::PostRepository repo;
    auto posts = post_service(repo);
    // A missing post is a 404 even when the body is invalid too.
    const auto existing = posts.find_for_update(id);
    if (!existing) {
        callback(ErrorResponse::not_found("post"));
        return;
    }
    Validation::Errors errs;
    const auto patch = parse_post_patch(body, errs);
    if (errs.any()) {
        callback(Validation::response_400(errs));
        return;
    }
    with_repo_errors(callback, "updatePost", [&] {
        const auto updated = posts.update(id, *existing, patch);
        callback(Response::ok({{"data", json(updated)}}));
    });
}

void PostsController::deletePost(const HttpRequestPtr& req,
                                 std::function<void(const HttpResponsePtr&)>&& callback,
                                 const std::string& id) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    with_repo_errors(callback, "deletePost", [&] {
        Repositories::PostRepository repo;
        post_service(repo).remove(id);
        callback(Response::ok({{"message", "Post deleted"}}));
    });
}

void PostsController::previewToken(const HttpRequestPtr& req,
                                   std::function<void(const HttpResponsePtr&)>&& callback,
                                   const std::string& id) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_valid_uuid(id, callback))
        return;
    with_repo_errors(callback, "previewToken", [&] {
        Repositories::PostRepository repo;
        const auto link = post_service(repo).preview_link(id);
        callback(Response::ok({{"data", {{"url", link.url}, {"expires_at", link.expires_at}}}}));
    });
}

std::optional<Domain::Post> PostsController::resolve_post(const std::string& slug, const std::string& preview) {
    Repositories::PostRepository repo;
    return post_service(repo).resolve(slug, preview);
}

void PostsController::publicListPosts(const HttpRequestPtr& req,
                                      std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_content_enabled(callback))
        return;
    // Hybrid contract: server-side filters + 1-based paging (?page=);
    // facets embedded on demand so the index needs exactly one request per
    // interaction. The RESPONSE envelope is the template's standard paginated
    // list contract ({data, total, limit, offset} — see Response::paginated /
    // ErrorResponse.hpp), not a bespoke shape.
    const auto query = parse_public_list(req);

    with_repo_errors(callback, "publicListPosts", [&] {
        Repositories::PostRepository repo;
        const auto page = post_service(repo).published(query.filter, query.limit, query.offset, query.with_facets);
        json data = page.items;
        json out = {{"data", data}, {"total", page.total}, {"limit", query.limit}, {"offset", query.offset}};
        if (page.facets)
            out["facets"] = {{"topics", facet_array(page.facets->first)}, {"tags", facet_array(page.facets->second)}};
        callback(Response::ok(out));
    });
}

void PostsController::publicGetPost(const HttpRequestPtr& req,
                                    std::function<void(const HttpResponsePtr&)>&& callback,
                                    const std::string& slug) {
    if (!require_content_enabled(callback))
        return;
    with_repo_errors(callback, "publicGetPost", [&] {
        auto found = resolve_post(slug, req->getParameter("preview"));
        if (!found) {
            callback(ErrorResponse::not_found("post"));
            return;
        }
        json data = json(*found);
        if (req->getParameter("include").find("adjacent") != std::string::npos) {
            Repositories::PostRepository repo;
            const auto [prev, next] = post_service(repo).neighbours(found->id);
            data["adjacent"] = {{"prev", adjacent_json(prev)}, {"next", adjacent_json(next)}};
        }
        callback(Response::ok({{"data", data}}));
    });
}

}  // namespace Api
