/**
 * @file PostStore.hpp
 * @brief What the post use cases need from storage, as an interface: they run
 *        against PostgreSQL in production and a fake in unit tests.
 */

#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "modules/content/domain/Post.hpp"
#include "platform/db/RepoErrors.hpp"

namespace Repositories {

// Derive from the generic repo bases so Api::with_repo_errors maps them to
// 409 / 404 instead of a bare 500 (see RepoErrors.hpp / HandlerSupport.hpp).
struct DuplicatePost : ConflictError {
    DuplicatePost() : ConflictError("slug_taken", "a post with that slug already exists") {}
};

struct PostNotFound : NotFoundError {
    PostNotFound() : NotFoundError("post") {}
};

// Public list filter (hybrid contract — server-side filters + paging): every
// field optional.
struct PublicListFilter {
    std::string topic;  // exact; "Other" also matches blank topics
    std::string tag;    // exact tag membership (comma-joined storage)
    std::string q;      // ILIKE over title+summary
};

// Admin list filter: like the public one but sees drafts, filters by status,
// and q additionally covers the slug (admins look posts up by slug).
struct AdminListFilter {
    std::string q;
    std::string status;  // "" | draft | published
    std::string topic;
    std::string tag;
};

// Writable fields parsed from a request body (id/timestamps are server-owned;
// published_at is derived from status transitions, not set directly).
struct PostInput {
    std::string slug;
    std::string title;
    std::string summary;
    std::string body;
    std::string status;             // draft | published
    std::string topic;              // section label
    std::vector<std::string> tags;  // keyword tags (stored comma-joined)
};

class PostStore {
public:
    // Facets over the CURRENT filter (the index chips reflect the result set):
    // topics with counts (blank topic groups as "Other"), and the top tags.
    struct FacetRow {
        std::string name;
        long count = 0;
    };
    /// Topics, then tags.
    using Facets = std::pair<std::vector<FacetRow>, std::vector<FacetRow>>;

    // Slug + last-modified date of a published post, for /sitemap.xml.
    struct SitemapEntry {
        std::string slug;
        std::string lastmod;  // YYYY-MM-DD
    };

    struct AdjacentRef {
        std::string slug;
        std::string title;
    };
    /// Previous (older), then next (newer).
    using Neighbours = std::pair<std::optional<AdjacentRef>, std::optional<AdjacentRef>>;

    virtual ~PostStore() = default;

    /// @p from_primary forces the primary (read-modify-write).
    virtual std::optional<Domain::Post> find(const std::string& id, bool from_primary = false) = 0;
    /// Throws DuplicatePost when the slug is taken.
    virtual Domain::Post create(const PostInput& in) = 0;
    /// Throws PostNotFound or DuplicatePost.
    virtual Domain::Post update(const std::string& id, const PostInput& in) = 0;
    /// Throws PostNotFound.
    virtual void remove(const std::string& id) = 0;
    virtual std::vector<Domain::Post> list_admin(const AdminListFilter& f, int limit, int offset) = 0;
    virtual long count_admin(const AdminListFilter& f) = 0;
    virtual std::vector<Domain::PostCard> list_published_cards(const PublicListFilter& f, int limit, int offset) = 0;
    virtual long count_published(const PublicListFilter& f = {}) = 0;
    virtual Facets facets(const PublicListFilter& f) = 0;
    virtual std::vector<SitemapEntry> list_published_for_sitemap() = 0;
    virtual Neighbours find_adjacent(const std::string& id) = 0;
    virtual std::optional<Domain::Post> find_published_by_slug(const std::string& slug) = 0;
    /// Any status: only for the draft-preview path, which checks a signed token.
    virtual std::optional<Domain::Post> find_by_slug_any(const std::string& slug) = 0;
};

}  // namespace Repositories
