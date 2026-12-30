/**
 * @file PostRepository.hpp
 * @brief All SQL touching `posts` lives in PostRepository.cpp. Controllers
 *        never touch pqxx directly.
 */

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "modules/content/data/PostStore.hpp"
#include "modules/content/domain/Post.hpp"

namespace Repositories {

class PostRepository {
public:
    // The row types of the interface PgPostStore puts in front of this class.
    using FacetRow = PostStore::FacetRow;
    using Facets = PostStore::Facets;
    using SitemapEntry = PostStore::SitemapEntry;
    using AdjacentRef = PostStore::AdjacentRef;
    using Neighbours = PostStore::Neighbours;

    // find / list / count are CrudBase's, instantiated in the .cpp.
    std::optional<Domain::Post> find(const std::string& id, bool from_primary = false);
    std::vector<Domain::Post> list(int limit = 100, int offset = 0);
    long count();

    Domain::Post create(const PostInput& in);
    Domain::Post update(const std::string& id, const PostInput& in);
    void remove(const std::string& id);

    std::vector<Domain::Post> list_admin(const AdminListFilter& f, int limit, int offset);
    long count_admin(const AdminListFilter& f);

    // ── Public reads (published only) ─────────────────────────────────────
    // Used by the unauthenticated public site. Drafts are never exposed here.

    // Lightweight list projection: no body column, and read_mins computed in
    // SQL (ceil(words / 200), floor 1) so the public index ships without any
    // Markdown bodies. Word count = whitespace-split token count of the trimmed
    // body, matching the frontend's old readMins() formula.
    std::vector<Domain::PostCard> list_published_cards(const PublicListFilter& f, int limit, int offset);
    long count_published(const PublicListFilter& f = {});
    Facets facets(const PublicListFilter& f);

    // Slug + last-modified date for every published post, newest first — feeds
    // the dynamic /sitemap.xml. lastmod prefers updated_at, falling back to
    // published_at, truncated to a date (W3C sitemap date form).
    std::vector<SitemapEntry> list_published_for_sitemap();

    // Prev (older) / next (newer) published neighbours in the public feed
    // order (published_at DESC). (published_at, id) row comparison breaks
    // equal-timestamp ties deterministically.
    Neighbours find_adjacent(const std::string& id);

    std::optional<Domain::Post> find_published_by_slug(const std::string& slug);

    // Any status — used only by the draft-preview path, which gates access on
    // a signed token bound to the post id. Never expose without that check.
    std::optional<Domain::Post> find_by_slug_any(const std::string& slug);
};

}  // namespace Repositories
