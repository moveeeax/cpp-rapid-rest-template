/**
 * @file ContentPagesController.cpp
 * @brief Bodies for src/modules/content/api/ContentPagesController.hpp — compiled once into
 *        app_core. Contract and the module-off degradation rules are
 *        documented on the declarations in the header.
 */

#include "modules/content/api/ContentPagesController.hpp"

#include <vector>

#include "modules/content/Enabled.hpp"
#include "modules/content/api/PostsController.hpp"
#include "modules/content/app/Sitemap.hpp"
#include "modules/content/data/PostRepository.hpp"
#include "platform/config/Config.hpp"
#include "platform/http/HandlerSupport.hpp"

namespace Api {

void ContentPagesController::post_markdown(const HttpRequestPtr& req,
                                           std::function<void(const HttpResponsePtr&)>&& callback,
                                           const std::string& slug) {
    if (!Core::content_enabled()) {
        callback(not_found_markdown());
        return;
    }
    with_repo_errors(callback, "post_markdown", [&] {
        auto found = PostsController::resolve_post(slug, req->getParameter("preview"));
        if (!found) {
            callback(not_found_markdown());
            return;
        }
        auto resp = HttpResponse::newHttpResponse();
        resp->setBody("# " + found->title + "\n\n" + found->body);
        // Drogon's CT_* enum has no Markdown entry — set the header directly.
        resp->setContentTypeString("text/markdown; charset=utf-8");
        callback(resp);
    });
}

void ContentPagesController::sitemap(const HttpRequestPtr& req,
                                     std::function<void(const HttpResponsePtr&)>&& callback) {
    (void)req;
    with_repo_errors(callback, "sitemap", [&] {
        std::vector<Repositories::PostRepository::SitemapEntry> entries;
        if (Core::content_enabled()) {
            Repositories::PostRepository repo;
            entries = repo.list_published_for_sitemap();
        }
        std::string xml = Content::render_sitemap(base_url(), entries);

        auto resp = HttpResponse::newHttpResponse();
        resp->setBody(std::move(xml));
        resp->setContentTypeString("application/xml; charset=utf-8");
        // Cheap SQL, but crawlers poll: an hour of caching is plenty fresh.
        resp->addHeader("Cache-Control", "public, max-age=3600");
        callback(resp);
    });
}

drogon::HttpResponsePtr ContentPagesController::not_found_markdown() {
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k404NotFound);
    resp->setContentTypeString("text/markdown; charset=utf-8");
    resp->setBody("# 404\n\nNot found.\n");
    return resp;
}

std::string ContentPagesController::base_url() {
    std::string base = "http://localhost:8080";
    if (Config::is_initialized())
        base = Config::get().get<std::string>("app.base_url", "APP_BASE_URL", base);
    if (!base.empty() && base.back() == '/')
        base.pop_back();
    return base;
}

}  // namespace Api
