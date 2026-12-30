#include "modules/content/app/PostService.hpp"

#include "platform/db/RepoErrors.hpp"
#include "platform/security/Tokens.hpp"
#include "platform/utils/Time.hpp"

namespace Content {

Repositories::PostInput merge_post(const Domain::Post& existing, const PostPatch& patch) {
    Repositories::PostInput in;
    in.slug = patch.slug.value_or(existing.slug);
    in.title = patch.title.value_or(existing.title);
    in.summary = patch.summary.value_or(existing.summary);
    in.body = patch.body.value_or(existing.body);
    in.status = patch.status.value_or(existing.status);
    in.topic = patch.topic.value_or(existing.topic);
    in.tags = patch.tags.value_or(existing.tags);
    return in;
}

PostPage PostService::list(const Repositories::AdminListFilter& filter, int limit, int offset) {
    if (!filter.status.empty() && filter.status != "draft" && filter.status != "published")
        throw Repositories::ValidationError("invalid_status", "status must be draft or published");
    PostPage page;
    page.items = posts_.list_admin(filter, limit, offset);
    page.total = posts_.count_admin(filter);
    return page;
}

Domain::Post PostService::get(const std::string& id) {
    auto found = posts_.find(id);
    if (!found)
        throw Repositories::PostNotFound{};
    return *found;
}

Domain::Post PostService::create(const Repositories::PostInput& input) {
    return posts_.create(input);
}

std::optional<Domain::Post> PostService::find_for_update(const std::string& id) {
    return posts_.find(id, /*from_primary=*/true);
}

Domain::Post PostService::update(const std::string& id, const Domain::Post& existing, const PostPatch& patch) {
    return posts_.update(id, merge_post(existing, patch));
}

void PostService::remove(const std::string& id) {
    posts_.remove(id);
}

PreviewLink PostService::preview_link(const std::string& id) {
    const auto post = get(id);
    const auto token = Security::Tokens::issue(secret_(), id, Security::Tokens::Purpose::Preview, kPreviewTtl);
    const auto exp = Utils::Time::epoch_to_iso8601(Utils::Time::now_epoch_seconds() + kPreviewTtl.count());
    return {"/posts/" + post.slug + "?preview=" + token, exp};
}

std::optional<Domain::Post> PostService::resolve(const std::string& slug, const std::string& preview) {
    if (preview.empty())
        return posts_.find_published_by_slug(slug);
    auto any = posts_.find_by_slug_any(slug);
    if (!any)
        return std::nullopt;
    if (any->status == "published")
        return any;
    auto vr = Security::Tokens::verify(secret_(), preview, Security::Tokens::Purpose::Preview);
    if (vr.ok && vr.sub == any->id)
        return any;
    return std::nullopt;  // invalid/expired/foreign token behaves like 404
}

PublishedPage PostService::published(const Repositories::PublicListFilter& filter,
                                     int limit,
                                     int offset,
                                     bool with_facets) {
    PublishedPage page;
    page.items = posts_.list_published_cards(filter, limit, offset);
    page.total = posts_.count_published(filter);
    if (with_facets)
        page.facets = posts_.facets(filter);
    return page;
}

Repositories::PostStore::Neighbours PostService::neighbours(const std::string& id) {
    return posts_.find_adjacent(id);
}

}  // namespace Content
