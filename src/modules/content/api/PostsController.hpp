/**
 * @file PostsController.hpp
 * @brief Post CRUD endpoints.
 *        Admin-gated; follows docs/CONVENTIONS.md.
 *        With the content module off (CONTENT_ENABLED=false, the default) these
 *        routes answer 404 before the handler runs (Module.cpp).
 *
 * Declarations only — the handler bodies live in PostsController.cpp
 * (compiled once into app_core; ADR 0003 as amended 2026-08-22). The route
 * macros (ADD_METHOD_TO) must stay in this header: Drogon's METHOD_LIST
 * registration is part of the class definition, and
 * The routes gate (scripts/gates) greps the *Controller.hpp headers for them.
 */

#pragma once

#include <functional>
#include <optional>
#include <string>

#include <drogon/HttpController.h>

#include <nlohmann/json_fwd.hpp>

#include "modules/content/domain/Post.hpp"

namespace Api {

using namespace drogon;
using json = nlohmann::json;

class PostsController : public HttpController<PostsController> {
public:
    METHOD_LIST_BEGIN
    // Admin CMS (ADMINISTER-gated): full CRUD over every post, drafts included.
    ADD_METHOD_TO(PostsController::listPosts, "/api/v1/posts", Get);
    ADD_METHOD_TO(PostsController::createPost, "/api/v1/posts", Post);
    ADD_METHOD_TO(PostsController::getPost, "/api/v1/posts/{1}", Get);
    ADD_METHOD_TO(PostsController::updatePost, "/api/v1/posts/{1}", Patch);
    ADD_METHOD_TO(PostsController::deletePost, "/api/v1/posts/{1}", Delete);
    ADD_METHOD_TO(PostsController::previewToken, "/api/v1/posts/{1}/preview-token", Post);
    // Public site (no auth): published posts only, addressed by slug.
    ADD_METHOD_TO(PostsController::publicListPosts, "/api/v1/public/posts", Get);
    ADD_METHOD_TO(PostsController::publicGetPost, "/api/v1/public/posts/{1}", Get);
    METHOD_LIST_END

    void listPosts(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    void createPost(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    void getPost(const HttpRequestPtr& req,
                 std::function<void(const HttpResponsePtr&)>&& callback,
                 const std::string& id);

    void updatePost(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& id);

    void deletePost(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& id);

    void previewToken(const HttpRequestPtr& req,
                      std::function<void(const HttpResponsePtr&)>&& callback,
                      const std::string& id);

    // Returns the post for slug honoring an optional ?preview= token:
    // published posts always; a draft only when the token verifies AND is
    // bound to this post. Shared with ContentPagesController::post_markdown.
    static std::optional<Domain::Post> resolve_post(const std::string& slug, const std::string& preview);

    // ── Public site (unauthenticated) ─────────────────────────────────────
    void publicListPosts(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);

    void publicGetPost(const HttpRequestPtr& req,
                       std::function<void(const HttpResponsePtr&)>&& callback,
                       const std::string& slug);
};

}  // namespace Api
