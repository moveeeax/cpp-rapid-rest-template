#include "modules/content/data/PgPostStore.hpp"

#include "modules/content/data/PostRepository.hpp"

namespace Content {

std::optional<Domain::Post> PgPostStore::find(const std::string& id, bool from_primary) {
    return Repositories::PostRepository{}.find(id, from_primary);
}

Domain::Post PgPostStore::create(const Repositories::PostInput& in) {
    return Repositories::PostRepository{}.create(in);
}

Domain::Post PgPostStore::update(const std::string& id, const Repositories::PostInput& in) {
    return Repositories::PostRepository{}.update(id, in);
}

void PgPostStore::remove(const std::string& id) {
    Repositories::PostRepository{}.remove(id);
}

std::vector<Domain::Post> PgPostStore::list_admin(const Repositories::AdminListFilter& f, int limit, int offset) {
    return Repositories::PostRepository{}.list_admin(f, limit, offset);
}

long PgPostStore::count_admin(const Repositories::AdminListFilter& f) {
    return Repositories::PostRepository{}.count_admin(f);
}

std::vector<Domain::PostCard> PgPostStore::list_published_cards(const Repositories::PublicListFilter& f,
                                                                int limit,
                                                                int offset) {
    return Repositories::PostRepository{}.list_published_cards(f, limit, offset);
}

long PgPostStore::count_published(const Repositories::PublicListFilter& f) {
    return Repositories::PostRepository{}.count_published(f);
}

PgPostStore::Facets PgPostStore::facets(const Repositories::PublicListFilter& f) {
    return Repositories::PostRepository{}.facets(f);
}

std::vector<PgPostStore::SitemapEntry> PgPostStore::list_published_for_sitemap() {
    return Repositories::PostRepository{}.list_published_for_sitemap();
}

PgPostStore::Neighbours PgPostStore::find_adjacent(const std::string& id) {
    return Repositories::PostRepository{}.find_adjacent(id);
}

std::optional<Domain::Post> PgPostStore::find_published_by_slug(const std::string& slug) {
    return Repositories::PostRepository{}.find_published_by_slug(slug);
}

std::optional<Domain::Post> PgPostStore::find_by_slug_any(const std::string& slug) {
    return Repositories::PostRepository{}.find_by_slug_any(slug);
}

}  // namespace Content
