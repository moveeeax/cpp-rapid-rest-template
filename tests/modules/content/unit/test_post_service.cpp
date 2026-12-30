/**
 * @file test_post_service.cpp
 * @brief The post use cases against an in-memory store: no database.
 */

#include <map>
#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "modules/content/app/PostService.hpp"
#include "modules/content/data/PostStore.hpp"
#include "platform/db/RepoErrors.hpp"
#include "platform/security/Tokens.hpp"

namespace {

constexpr const char* kSecret = "post-service-test-secret";

/// Posts by id. Records what the use cases asked for.
struct FakePostStore : Repositories::PostStore {
    std::map<std::string, Domain::Post> posts;
    Repositories::PostInput written;
    bool read_primary = false;
    int lists = 0;
    int facet_reads = 0;

    std::optional<Domain::Post> find(const std::string& id, bool from_primary) override {
        read_primary = from_primary;
        const auto it = posts.find(id);
        if (it == posts.end())
            return std::nullopt;
        return it->second;
    }
    Domain::Post create(const Repositories::PostInput& in) override {
        written = in;
        return {};
    }
    Domain::Post update(const std::string&, const Repositories::PostInput& in) override {
        written = in;
        return {};
    }
    void remove(const std::string& id) override {
        if (posts.erase(id) == 0)
            throw Repositories::PostNotFound{};
    }
    std::vector<Domain::Post> list_admin(const Repositories::AdminListFilter&, int, int) override {
        ++lists;
        return {};
    }
    long count_admin(const Repositories::AdminListFilter&) override { return static_cast<long>(posts.size()); }
    std::vector<Domain::PostCard> list_published_cards(const Repositories::PublicListFilter&, int, int) override {
        return {};
    }
    long count_published(const Repositories::PublicListFilter&) override { return 0; }
    Facets facets(const Repositories::PublicListFilter&) override {
        ++facet_reads;
        return {};
    }
    std::vector<SitemapEntry> list_published_for_sitemap() override { return {}; }
    Neighbours find_adjacent(const std::string&) override { return {}; }
    std::optional<Domain::Post> find_published_by_slug(const std::string& slug) override {
        auto found = find_by_slug_any(slug);
        if (found && found->status != "published")
            return std::nullopt;
        return found;
    }
    std::optional<Domain::Post> find_by_slug_any(const std::string& slug) override {
        for (const auto& [id, post] : posts)
            if (post.slug == slug)
                return post;
        return std::nullopt;
    }
};

class PostServiceTest : public ::testing::Test {
protected:
    FakePostStore store;
    int secret_reads = 0;

    Content::PostService service() {
        return {store, [this] {
                    ++secret_reads;
                    return std::string(kSecret);
                }};
    }

    void add(const std::string& id, const std::string& slug, const std::string& status) {
        Domain::Post p;
        p.id = id;
        p.slug = slug;
        p.title = "Title";
        p.status = status;
        p.tags = {"k8s"};
        store.posts[id] = p;
    }

    static std::string preview_token(const std::string& post_id) {
        return Security::Tokens::issue(kSecret, post_id, Security::Tokens::Purpose::Preview, Content::kPreviewTtl);
    }
};

TEST_F(PostServiceTest, AnUnknownStatusFilterReadsNothing) {
    Repositories::AdminListFilter filter;
    filter.status = "archived";
    EXPECT_THROW(service().list(filter, 50, 0), Repositories::ValidationError);
    EXPECT_EQ(store.lists, 0);
}

TEST_F(PostServiceTest, APatchKeepsWhatItOmits) {
    add("a", "hello", "published");
    const auto existing = service().find_for_update("a");
    ASSERT_TRUE(existing.has_value());
    EXPECT_TRUE(store.read_primary);

    Content::PostPatch patch;
    patch.title = "New title";
    service().update("a", *existing, patch);
    EXPECT_EQ(store.written.title, "New title");
    EXPECT_EQ(store.written.slug, "hello");
    EXPECT_EQ(store.written.status, "published");
    EXPECT_EQ(store.written.tags, std::vector<std::string>{"k8s"});
}

TEST_F(PostServiceTest, APatchCanClearTheTags) {
    add("a", "hello", "draft");
    Content::PostPatch patch;
    patch.tags = std::vector<std::string>{};
    service().update("a", store.posts["a"], patch);
    EXPECT_TRUE(store.written.tags.empty());
}

TEST_F(PostServiceTest, AMissingPostIsNotFound) {
    EXPECT_THROW(service().get("nope"), Repositories::NotFoundError);
    EXPECT_THROW(service().preview_link("nope"), Repositories::NotFoundError);
    EXPECT_EQ(secret_reads, 0);
}

TEST_F(PostServiceTest, APreviewLinkOpensItsDraft) {
    add("a", "wip", "draft");
    const auto link = service().preview_link("a");
    const std::string prefix = "/posts/wip?preview=";
    ASSERT_EQ(link.url.rfind(prefix, 0), 0u) << link.url;
    EXPECT_TRUE(service().resolve("wip", link.url.substr(prefix.size())).has_value());
}

TEST_F(PostServiceTest, ADraftStaysHiddenWithoutItsOwnToken) {
    add("a", "wip", "draft");
    EXPECT_FALSE(service().resolve("wip", "").has_value());
    EXPECT_FALSE(service().resolve("wip", "garbage").has_value());
    EXPECT_FALSE(service().resolve("wip", preview_token("b")).has_value());
}

TEST_F(PostServiceTest, APublishedPostNeedsNoSecret) {
    add("a", "live", "published");
    EXPECT_TRUE(service().resolve("live", "").has_value());
    EXPECT_TRUE(service().resolve("live", "garbage").has_value());
    EXPECT_EQ(secret_reads, 0);
}

TEST_F(PostServiceTest, FacetsAreReadOnlyOnDemand) {
    EXPECT_FALSE(service().published({}, 10, 0, false).facets.has_value());
    EXPECT_EQ(store.facet_reads, 0);
    EXPECT_TRUE(service().published({}, 10, 0, true).facets.has_value());
    EXPECT_EQ(store.facet_reads, 1);
}

}  // namespace
