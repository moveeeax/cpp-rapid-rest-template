/**
 * @file UploadController.cpp
 * @brief Bodies for src/modules/content/api/UploadController.hpp — compiled once into
 *        app_core. Contract, module gating and the local-vs-CDN serving
 *        rules are documented on the declarations in the header; the upload
 *        rules live in app/Uploads.
 */

#include "modules/content/api/UploadController.hpp"

#include <optional>
#include <utility>

#include <drogon/MultiPart.h>

#include <nlohmann/json.hpp>

#include "modules/content/Enabled.hpp"
#include "modules/content/app/Uploads.hpp"
#include "platform/config/Config.hpp"
#include "platform/http/Guards.hpp"
#include "platform/http/HandlerSupport.hpp"
#include "platform/http/RequestUtils.hpp"
#include "platform/storage/Storage.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

void UploadController::upload(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);

    MultiPartParser parser;
    if (parser.parse(req) != 0 || parser.getFiles().empty()) {
        callback(ErrorResponse::bad_request("no_file", "Expected a multipart file upload"));
        return;
    }
    const auto& file = parser.getFiles()[0];

    // Validated on a view: the (up to 5 MB) body is copied only when stored.
    const std::string_view bytes = file.fileContent();
    Content::ImageKind kind;
    if (!with_repo_errors(
            callback, "upload", [&] { kind = Content::check_image(std::string(file.getFileExtension()), bytes); }))
        return;

    if (!require_storage(callback))
        return;

    with_repo_errors(callback, "upload", [&] {
        const auto stored = Content::store_image(Storage::get(), kind, bytes);
        callback(Response::created({{"data", {{"key", stored.key}, {"url", stored.url}}}}));
    });
}

void UploadController::listUploads(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!require_storage(callback))
        return;
    const auto page = parse_page_params(req, /*default_limit=*/50, /*max_limit=*/200);
    with_repo_errors(callback, "listUploads", [&] {
        const auto uploads = Content::list_uploads(Storage::get(), page.limit, page.offset);
        json data = json::array();
        for (const auto& item : uploads.items)
            data.push_back({{"key", item.key},
                            {"name", item.name},
                            {"url", item.url},
                            {"size_bytes", item.size_bytes},
                            {"content_type", item.content_type},
                            {"created_at", item.created_at}});
        callback(Response::paginated(data, static_cast<long>(uploads.total), page.limit, page.offset));
    });
}

void UploadController::deleteUpload(const HttpRequestPtr& req,
                                    std::function<void(const HttpResponsePtr&)>&& callback,
                                    const std::string& name) {
    if (!require_content_enabled(callback))
        return;
    API_REQUIRE_ADMIN(req, callback);
    if (!Content::is_upload_name(name)) {
        callback(ErrorResponse::bad_request("invalid_name", "Expected a single-segment object name"));
        return;
    }
    if (!require_storage(callback))
        return;
    with_repo_errors(callback, "deleteUpload", [&] {
        Content::delete_upload(Storage::get(), name);
        callback(Response::ok({{"message", "Upload deleted"}}));
    });
}

void UploadController::serveUpload(const HttpRequestPtr&,
                                   std::function<void(const HttpResponsePtr&)>&& callback,
                                   const std::string& key) {
    auto no_such_upload = [&] { callback(ErrorResponse::not_found("upload")); };
    if (!Core::content_enabled()) {
        no_such_upload();
        return;
    }
    const auto type = Content::servable_type(key);
    if (!type || !Storage::is_initialized() || !serves_uploads_locally()) {
        no_such_upload();
        return;
    }
    with_repo_errors(callback, "serveUpload", [&] {
        auto bytes = Content::read_upload(Storage::get(), key);
        auto resp = HttpResponse::newHttpResponse();
        resp->setBody(std::move(bytes));
        resp->setContentTypeString(*type);
        // Keys are random and an object is never rewritten in place.
        resp->addHeader("Cache-Control", "public, max-age=31536000, immutable");
        callback(resp);
    });
}

bool UploadController::serves_uploads_locally() {
    if (!Config::is_initialized())
        return false;
    auto& cfg = Config::get();
    if (cfg.get<std::string>("storage.backend", "STORAGE_BACKEND", "local") != "local")
        return false;
    return cfg.get<std::string>("storage.public_base_url", "STORAGE_PUBLIC_BASE_URL", "").empty();
}

bool UploadController::require_storage(const std::function<void(const HttpResponsePtr&)>& callback) {
    if (Storage::is_initialized())
        return true;
    callback(ErrorResponse::service_unavailable("storage_unavailable", "Storage backend not configured"));
    return false;
}

}  // namespace Api
