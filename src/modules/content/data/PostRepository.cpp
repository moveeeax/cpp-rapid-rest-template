#include "modules/content/data/PostRepository.hpp"

#include <initializer_list>
#include <pqxx/pqxx>
#include <utility>

#include "platform/db/CrudBase.hpp"
#include "platform/db/Database.hpp"
#include "platform/db/SqlErrors.hpp"

namespace Repositories {

namespace {

// CrudBase supplies find(id) / list(limit, offset) / count() from these four
// constants — only the bespoke writes/reads below are hand-written.
struct PostTable : CrudBase<PostTable, Domain::Post, std::string> {
    static constexpr const char* kTable = "posts";
    static constexpr const char* kColumns =
        "id, slug, title, summary, body, status, topic, tags, published_at, created_at, updated_at";
    static constexpr const char* kIdColumn = "id";
    static constexpr const char* kOrderBy = "created_at DESC";
};

// Escape LIKE metacharacters so a literal '%' in q can't scan everything.
std::string escape_like(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 4);
    for (char c : s) {
        if (c == '%' || c == '_' || c == '\\')
            out += '\\';
        out += c;
    }
    return out;
}

// Shared clause builders for the two WHERE assemblers below. Values are
// inlined via the underlying pqxx transaction's esc() (TracingTxn::raw())
// — pqxx has no named params and the clause shape varies per filter.

// Exact tag membership over the comma-joined storage.
template <typename Txn>
std::string tag_clause(Txn& txn, const std::string& tag) {
    return " AND (',' || tags || ',') LIKE ('%,' || '" + txn.raw().esc(escape_like(tag)) + "' || ',%')";
}

// Case-insensitive substring match of q over @p cols, OR-joined.
template <typename Txn>
std::string ilike_clause(Txn& txn, const std::string& q, std::initializer_list<const char*> cols) {
    const std::string qq = txn.raw().esc(escape_like(q));
    std::string clause = " AND (";
    bool first = true;
    for (const char* col : cols) {
        if (!first)
            clause += " OR ";
        first = false;
        clause += col;
        clause += " ILIKE '%" + qq + "%'";
    }
    clause += ")";
    return clause;
}

// WHERE clause for public reads.
template <typename Txn>
std::string public_where(Txn& txn, const PublicListFilter& f) {
    std::string w = "status = 'published'";
    if (!f.topic.empty()) {
        if (f.topic == "Other")
            w += " AND (btrim(topic) = '' OR topic = 'Other')";
        else
            w += " AND topic = '" + txn.raw().esc(f.topic) + "'";
    }
    if (!f.tag.empty())
        w += tag_clause(txn, f.tag);
    if (!f.q.empty())
        w += ilike_clause(txn, f.q, {"title", "summary"});
    return w;
}

// Admin variant: sees drafts (status filter instead of the published
// pin), and q additionally covers the slug.
template <typename Txn>
std::string admin_where(Txn& txn, const AdminListFilter& f) {
    std::string w = "TRUE";
    if (!f.status.empty())
        w += " AND status = '" + txn.raw().esc(f.status) + "'";
    if (!f.topic.empty())
        w += " AND topic = '" + txn.raw().esc(f.topic) + "'";
    if (!f.tag.empty())
        w += tag_clause(txn, f.tag);
    if (!f.q.empty())
        w += ilike_clause(txn, f.q, {"title", "slug", "summary"});
    return w;
}

}  // namespace

std::optional<Domain::Post> PostRepository::find(const std::string& id, bool from_primary) {
    return PostTable{}.find(id, from_primary);
}

std::vector<Domain::Post> PostRepository::list(int limit, int offset) {
    return PostTable{}.list(limit, offset);
}

long PostRepository::count() {
    return PostTable{}.count();
}

Domain::Post PostRepository::create(const PostInput& in) {
    // published_at is server-chosen (not user input), so pick the literal in
    // C++ rather than reuse the status parameter in a CASE — Postgres rejects
    // a parameter inferred as two types (varchar column + text comparison).
    const char* published_expr = in.status == "published" ? "now()" : "NULL";
    return detail::translate_sql(
        [&] {
            return Database::get().execute_write([&](auto& txn) {
                auto r = txn.exec_params(
                    std::string("INSERT INTO posts (slug, title, summary, body, status, topic, tags, published_at) "
                                "VALUES ($1, $2, $3, $4, $5, $6, $7, ") +
                        published_expr + ") RETURNING " + PostTable::kColumns,
                    in.slug,
                    in.title,
                    in.summary,
                    in.body,
                    in.status,
                    in.topic,
                    Domain::join_tags(in.tags));
                return Domain::Post::from_row(r[0]);
            });
        },
        detail::throw_on<DuplicatePost>("23505"));
}

Domain::Post PostRepository::update(const std::string& id, const PostInput& in) {
    // First publish stamps published_at; an already-published edit keeps it
    // (COALESCE); back to draft clears it. Chosen in C++ so the status param
    // isn't reused in a CASE (Postgres rejects a two-typed parameter).
    const char* published_expr = in.status == "published" ? "COALESCE(published_at, now())" : "NULL";
    return detail::translate_sql(
        [&] {
            return Database::get().execute_write([&](auto& txn) {
                auto r = txn.exec_params(
                    std::string("UPDATE posts SET slug = $2, title = $3, summary = $4, body = $5, status = $6, "
                                "topic = $7, tags = $8, published_at = ") +
                        published_expr + " WHERE id = $1 RETURNING " + PostTable::kColumns,
                    id,
                    in.slug,
                    in.title,
                    in.summary,
                    in.body,
                    in.status,
                    in.topic,
                    Domain::join_tags(in.tags));
                if (r.empty())
                    throw PostNotFound{};
                return Domain::Post::from_row(r[0]);
            });
        },
        detail::throw_on<DuplicatePost>("23505"));
}

void PostRepository::remove(const std::string& id) {
    Database::get().execute_write([&](auto& txn) {
        auto r = txn.exec_params("DELETE FROM posts WHERE id = $1 RETURNING id", id);
        if (r.empty())
            throw PostNotFound{};
        return 0;
    });
}

std::vector<Domain::Post> PostRepository::list_admin(const AdminListFilter& f, int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(std::string("SELECT ") + PostTable::kColumns + " FROM posts WHERE " +
                                     admin_where(txn, f) + " ORDER BY created_at DESC LIMIT $1 OFFSET $2",
                                 limit,
                                 offset);
        std::vector<Domain::Post> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(Domain::Post::from_row(row));
        return out;
    });
}

long PostRepository::count_admin(const AdminListFilter& f) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec("SELECT count(*) FROM posts WHERE " + admin_where(txn, f));
        return r[0][0].template as<long>();
    });
}

std::vector<Domain::PostCard> PostRepository::list_published_cards(const PublicListFilter& f, int limit, int offset) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(
            "SELECT slug, title, summary, topic, tags, published_at, "
            "GREATEST(1, CEIL(array_length(regexp_split_to_array(trim(body), '\\s+'), 1)::numeric / 200))::int "
            "AS read_mins FROM posts WHERE " +
                public_where(txn, f) + " ORDER BY published_at DESC, id DESC LIMIT $1 OFFSET $2",
            limit,
            offset);
        std::vector<Domain::PostCard> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back(Domain::PostCard::from_row(row));
        return out;
    });
}

long PostRepository::count_published(const PublicListFilter& f) {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec("SELECT count(*) FROM posts WHERE " + public_where(txn, f));
        return r[0][0].template as<long>();
    });
}

PostStore::Facets PostRepository::facets(const PublicListFilter& f) {
    return Database::get().execute_read([&](auto& txn) {
        std::pair<std::vector<FacetRow>, std::vector<FacetRow>> out;
        auto topics = txn.exec(
            "SELECT COALESCE(NULLIF(btrim(topic), ''), 'Other') AS name, count(*)::bigint AS c "
            "FROM posts WHERE " +
            public_where(txn, f) + " GROUP BY 1 ORDER BY c DESC, name ASC");
        for (const auto& row : topics)
            out.first.push_back({row["name"].template as<std::string>(), row["c"].template as<long>()});
        auto tags = txn.exec(
            "SELECT btrim(t) AS name, count(*)::bigint AS c FROM posts, "
            "LATERAL unnest(string_to_array(tags, ',')) AS t "
            "WHERE " +
            public_where(txn, f) +
            " AND btrim(t) <> '' "
            "GROUP BY 1 ORDER BY c DESC, name ASC LIMIT 30");
        for (const auto& row : tags)
            out.second.push_back({row["name"].template as<std::string>(), row["c"].template as<long>()});
        return out;
    });
}

std::vector<PostStore::SitemapEntry> PostRepository::list_published_for_sitemap() {
    return Database::get().execute_read([&](auto& txn) {
        auto r = txn.exec_params(
            "SELECT slug, to_char(COALESCE(updated_at, published_at), 'YYYY-MM-DD') AS lastmod "
            "FROM posts WHERE status = 'published' ORDER BY published_at DESC");
        std::vector<SitemapEntry> out;
        out.reserve(r.size());
        for (const auto& row : r)
            out.push_back({row["slug"].template as<std::string>(),
                           row["lastmod"].is_null() ? std::string{} : row["lastmod"].template as<std::string>()});
        return out;
    });
}

PostStore::Neighbours PostRepository::find_adjacent(const std::string& id) {
    return Database::get().execute_read([&](auto& txn) {
        std::pair<std::optional<AdjacentRef>, std::optional<AdjacentRef>> out;
        auto prev = txn.exec_params(  // older
            "SELECT slug, title FROM posts WHERE status='published' AND "
            "(published_at, id) < (SELECT published_at, id FROM posts WHERE id=$1) "
            "ORDER BY published_at DESC, id DESC LIMIT 1",
            id);
        if (!prev.empty())
            out.first =
                AdjacentRef{prev[0]["slug"].template as<std::string>(), prev[0]["title"].template as<std::string>()};
        auto next = txn.exec_params(  // newer
            "SELECT slug, title FROM posts WHERE status='published' AND "
            "(published_at, id) > (SELECT published_at, id FROM posts WHERE id=$1) "
            "ORDER BY published_at ASC, id ASC LIMIT 1",
            id);
        if (!next.empty())
            out.second =
                AdjacentRef{next[0]["slug"].template as<std::string>(), next[0]["title"].template as<std::string>()};
        return out;
    });
}

std::optional<Domain::Post> PostRepository::find_published_by_slug(const std::string& slug) {
    return Database::get().execute_read([&](auto& txn) -> std::optional<Domain::Post> {
        auto r = txn.exec_params(
            std::string("SELECT ") + PostTable::kColumns + " FROM posts WHERE slug = $1 AND status = 'published'",
            slug);
        if (r.empty())
            return std::nullopt;
        return Domain::Post::from_row(r[0]);
    });
}

std::optional<Domain::Post> PostRepository::find_by_slug_any(const std::string& slug) {
    return Database::get().execute_read([&](auto& txn) -> std::optional<Domain::Post> {
        auto r = txn.exec_params(std::string("SELECT ") + PostTable::kColumns + " FROM posts WHERE slug = $1", slug);
        if (r.empty())
            return std::nullopt;
        return Domain::Post::from_row(r[0]);
    });
}

}  // namespace Repositories
