/**
 * @file PostService.hpp
 * @brief What can be done with posts: the admin CMS, the public reads and the
 *        draft preview link. No HTTP and no SQL here; failures are the error
 *        types with_repo_errors() maps.
 */

#pragma once

#include <chrono>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "modules/content/data/PostStore.hpp"
#include "modules/content/domain/Post.hpp"

namespace Content {

// Draft preview: a stateless HMAC token (purpose=preview, sub=post id,
// 1h TTL). Reusable within its TTL, nothing stored server-side; the link
// works for anyone holding it — that's the point of "send to my phone".
inline constexpr std::chrono::seconds kPreviewTtl{3600};

struct PostPage {
    std::vector<Domain::Post> items;
    long total{0};
};

struct PublishedPage {
    std::vector<Domain::PostCard> items;
    long total{0};
    std::optional<Repositories::PostStore::Facets> facets;  // only when asked for
};

struct PreviewLink {
    std::string url;
    std::string expires_at;
};

/// Empty members keep their current value.
struct PostPatch {
    std::optional<std::string> slug;
    std::optional<std::string> title;
    std::optional<std::string> summary;
    std::optional<std::string> body;
    std::optional<std::string> status;
    std::optional<std::string> topic;
    std::optional<std::vector<std::string>> tags;
};

/// The patch laid over @p existing. An omitted field keeps its current value —
/// crucially, omitting "status" does not unpublish the post and drop its
/// published_at (the store derives published_at from the status it is handed).
Repositories::PostInput merge_post(const Domain::Post& existing, const PostPatch& patch);

class PostService {
public:
    /// Asked for only when a preview token is issued or checked.
    using Secret = std::function<std::string()>;

    PostService(Repositories::PostStore& posts, Secret preview_secret)
        : posts_(posts), secret_(std::move(preview_secret)) {}

    /// Drafts included. The filter's status is "", "draft" or "published".
    PostPage list(const Repositories::AdminListFilter& filter, int limit, int offset);
    Domain::Post get(const std::string& id);
    Domain::Post create(const Repositories::PostInput& input);
    /// The merge base of update(). Read from the PRIMARY: this is a
    /// read-modify-write, so a lagging replica would make a partial PATCH
    /// silently revert whatever the omitted fields were last set to.
    std::optional<Domain::Post> find_for_update(const std::string& id);
    Domain::Post update(const std::string& id, const Domain::Post& existing, const PostPatch& patch);
    void remove(const std::string& id);
    PreviewLink preview_link(const std::string& id);

    /// Published posts always; a draft only when @p preview verifies AND is
    /// bound to this post.
    std::optional<Domain::Post> resolve(const std::string& slug, const std::string& preview);
    PublishedPage published(const Repositories::PublicListFilter& filter, int limit, int offset, bool with_facets);
    Repositories::PostStore::Neighbours neighbours(const std::string& id);

private:
    Repositories::PostStore& posts_;
    Secret secret_;
};

}  // namespace Content
