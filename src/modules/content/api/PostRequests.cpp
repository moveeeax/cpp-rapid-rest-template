#include "modules/content/api/PostRequests.hpp"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "platform/http/RequestUtils.hpp"

namespace Api {

namespace {

// The "tags" field (optional array of non-empty keyword strings, stored
// comma-joined so commas/line-breaks are rejected). Only call when the body
// carries "tags".
std::vector<std::string> validate_tags(const nlohmann::json& body, Validation::Errors& errs) {
    std::vector<std::string> tags;
    if (!body["tags"].is_array()) {
        errs.add("tags", "not_array", "must be an array of strings");
        return tags;
    }
    for (const auto& t : body["tags"]) {
        if (!t.is_string()) {
            errs.add("tags", "not_string", "each tag must be a string");
            break;
        }
        std::string s = t.get<std::string>();
        std::size_t b = s.find_first_not_of(" \t");
        std::size_t e = s.find_last_not_of(" \t");
        if (b == std::string::npos)
            continue;  // blank tag → skip silently
        s = s.substr(b, e - b + 1);
        if (s.size() > 40) {
            errs.add("tags", "too_long", "each tag max length 40");
            break;
        }
        if (s.find(',') != std::string::npos || s.find('\n') != std::string::npos ||
            s.find('\r') != std::string::npos) {
            errs.add("tags", "invalid", "a tag must not contain commas or line breaks");
            break;
        }
        tags.push_back(std::move(s));
    }
    return tags;
}

// Every field PRESENT in the body (type, length, enum, slug format). Shared by
// create and the partial update; presence is the caller's concern.
void validate_present_fields(const nlohmann::json& body, Validation::Errors& errs) {
    if (body.contains("slug"))
        Validation::string_length(errs, body, "slug", 1, 160);
    if (body.contains("title"))
        Validation::string_length(errs, body, "title", 1, 255);
    if (body.contains("topic"))
        Validation::string_length(errs, body, "topic", 0, 80);
    if (body.contains("status"))
        Validation::one_of(errs, body, "status", {"draft", "published"});
    // Optional string fields must be strings when present — body.value(k,"")
    // throws type_error.306 on a non-string, escaping the handler as a 500.
    for (const char* k : {"summary", "body", "status", "topic", "title"})
        if (body.contains(k) && !body[k].is_null() && !body[k].is_string())
            errs.add(k, "not_string", std::string(k) + " must be a string");
    // Slug is the public URL key: a clean path segment only.
    if (body.contains("slug") && body["slug"].is_string()) {
        const std::string s = body["slug"].get<std::string>();
        bool ok = !s.empty();
        for (char c : s)
            if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'))
                ok = false;
        if (!ok || s.front() == '-' || s.back() == '-')
            errs.add(
                "slug", "invalid", "slug must be lowercase letters, digits and hyphens (no leading/trailing hyphen)");
    }
}

}  // namespace

Repositories::PostInput parse_new_post(const nlohmann::json& body, Validation::Errors& errors) {
    Validation::require(errors, body, "slug");
    Validation::require(errors, body, "title");
    validate_present_fields(body, errors);
    std::vector<std::string> tags;
    if (body.contains("tags") && !body["tags"].is_null())
        tags = validate_tags(body, errors);
    if (errors.any())
        return {};
    // Null-safe reads: validate_present_fields lets an explicit null through
    // (absent and null both mean "take the default"), but body.value(k, d)
    // throws type_error.302 on a null — a 500 for a client that serializes
    // empty optionals as null. Same pattern parse_post_patch uses.
    Repositories::PostInput in;
    in.slug = body["slug"].get<std::string>();
    in.title = body["title"].get<std::string>();
    in.summary = Validation::opt_string(body, "summary").value_or(std::string{});
    in.body = Validation::opt_string(body, "body").value_or(std::string{});
    in.status = Validation::opt_string(body, "status").value_or(std::string{"draft"});
    in.topic = Validation::opt_string(body, "topic").value_or(std::string{});
    in.tags = std::move(tags);
    return in;
}

Content::PostPatch parse_post_patch(const nlohmann::json& body, Validation::Errors& errors) {
    validate_present_fields(body, errors);
    const bool has_tags = body.contains("tags") && !body["tags"].is_null();
    std::vector<std::string> tags;
    if (has_tags)
        tags = validate_tags(body, errors);
    if (errors.any())
        return {};
    Content::PostPatch patch;
    patch.slug = Validation::opt_string(body, "slug");
    patch.title = Validation::opt_string(body, "title");
    patch.summary = Validation::opt_string(body, "summary");
    patch.body = Validation::opt_string(body, "body");
    patch.status = Validation::opt_string(body, "status");
    patch.topic = Validation::opt_string(body, "topic");
    if (has_tags)
        patch.tags = std::move(tags);
    return patch;
}

Repositories::AdminListFilter parse_admin_list(const drogon::HttpRequestPtr& req) {
    Repositories::AdminListFilter f;
    f.q = req->getParameter("q");
    f.status = req->getParameter("status");
    f.topic = req->getParameter("topic");
    f.tag = req->getParameter("tag");
    return f;
}

PublicListQuery parse_public_list(const drogon::HttpRequestPtr& req) {
    PublicListQuery query;
    // limit is hard-clamped to 50 — the old fetch-the-whole-feed ?limit=1000
    // pattern is gone. offset is the 0-based equivalent of the 1-based page
    // query param, derived once and used for both the read and the response
    // body so they can't disagree.
    query.limit = clamp_int(req->getParameter("limit"), 10, 1, 50);
    const int page = clamp_int(req->getParameter("page"), 1, 1, 1000000);
    query.offset = (page - 1) * query.limit;
    query.filter.topic = req->getParameter("topic");
    query.filter.tag = req->getParameter("tag");
    query.filter.q = req->getParameter("q");
    query.with_facets = req->getParameter("include").find("facets") != std::string::npos;
    return query;
}

}  // namespace Api
