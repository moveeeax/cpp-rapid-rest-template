/**
 * @file PgPostStore.hpp
 * @brief PostStore over PostgreSQL.
 */

#pragma once

#include "modules/content/data/PostStore.hpp"

namespace Content {

class PgPostStore : public Repositories::PostStore {
public:
    std::optional<Domain::Post> find(const std::string& id, bool from_primary) override;
    Domain::Post create(const Repositories::PostInput& in) override;
    Domain::Post update(const std::string& id, const Repositories::PostInput& in) override;
    void remove(const std::string& id) override;
    std::vector<Domain::Post> list_admin(const Repositories::AdminListFilter& f, int limit, int offset) override;
    long count_admin(const Repositories::AdminListFilter& f) override;
    std::vector<Domain::PostCard> list_published_cards(const Repositories::PublicListFilter& f,
                                                       int limit,
                                                       int offset) override;
    long count_published(const Repositories::PublicListFilter& f) override;
    Facets facets(const Repositories::PublicListFilter& f) override;
    std::vector<SitemapEntry> list_published_for_sitemap() override;
    Neighbours find_adjacent(const std::string& id) override;
    std::optional<Domain::Post> find_published_by_slug(const std::string& slug) override;
    std::optional<Domain::Post> find_by_slug_any(const std::string& slug) override;
};

}  // namespace Content
