/**
 * @file test_upload_service.cpp
 * @brief The upload rules against an in-memory storage backend.
 */

#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "modules/content/app/Uploads.hpp"
#include "platform/db/RepoErrors.hpp"

namespace {

const std::string kPng("\x89PNG\r\n\x1a\n", 8);

struct FakeStorage : Storage::StorageBackend {
    std::map<std::string, std::string> objects;
    bool broken = false;

    void check() const {
        if (broken)
            throw std::runtime_error("storage down");
    }
    void put(const std::string& key, const std::string& bytes, const std::string&) override {
        check();
        objects[key] = bytes;
    }
    std::optional<std::string> get(const std::string& key) override {
        check();
        const auto it = objects.find(key);
        if (it == objects.end())
            return std::nullopt;
        return it->second;
    }
    bool remove(const std::string& key) override { return objects.erase(key) > 0; }
    bool exists(const std::string& key) override { return objects.count(key) > 0; }
    std::vector<ObjectInfo> list(const std::string&) override {
        std::vector<ObjectInfo> out;
        for (const auto& [key, bytes] : objects)
            out.push_back({key, bytes.size(), ""});
        return out;
    }
    std::string url(const std::string& key) override { return "/uploads/" + key; }
};

template <typename Fn>
std::string rejection(Fn&& fn) {
    try {
        fn();
    } catch (const Repositories::ValidationError& e) {
        return e.code();
    } catch (const Repositories::UnavailableError& e) {
        return e.code();
    }
    return "";
}

TEST(UploadServiceTest, ChecksExtensionThenSizeThenContent) {
    const std::string too_big(Content::kMaxUploadBytes + 1, 'x');
    EXPECT_EQ(rejection([&] { Content::check_image("svg", too_big); }), "unsupported_type");
    EXPECT_EQ(rejection([&] { Content::check_image("png", too_big); }), "bad_size");
    EXPECT_EQ(rejection([&] { Content::check_image("png", ""); }), "bad_size");
    EXPECT_EQ(rejection([&] { Content::check_image("png", "<html>"); }), "bad_content");

    const auto kind = Content::check_image("PNG", kPng);
    EXPECT_EQ(kind.ext, "png");
    EXPECT_EQ(kind.content_type, "image/png");
}

TEST(UploadServiceTest, StoresUnderARandomKeyInPosts) {
    FakeStorage storage;
    const auto stored = Content::store_image(storage, {"png", "image/png"}, kPng);
    EXPECT_EQ(stored.key.rfind("posts/", 0), 0u) << stored.key;
    EXPECT_EQ(stored.url, "/uploads/" + stored.key);
    EXPECT_EQ(storage.objects[stored.key], kPng);
}

TEST(UploadServiceTest, ABrokenBackendIsUnavailable) {
    FakeStorage storage;
    storage.broken = true;
    EXPECT_EQ(rejection([&] { Content::store_image(storage, {"png", "image/png"}, kPng); }), "storage_error");
    EXPECT_EQ(rejection([&] { Content::read_upload(storage, "posts/a.png"); }), "storage_error");
}

TEST(UploadServiceTest, ListsOnePage) {
    FakeStorage storage;
    storage.objects = {{"posts/a.png", "1"}, {"posts/b.gif", "22"}, {"posts/c", "333"}};
    const auto page = Content::list_uploads(storage, 2, 1);
    EXPECT_EQ(page.total, 3u);
    ASSERT_EQ(page.items.size(), 2u);
    EXPECT_EQ(page.items[0].name, "b.gif");
    EXPECT_EQ(page.items[0].content_type, "image/gif");
    EXPECT_EQ(page.items[1].content_type, "application/octet-stream");
    EXPECT_TRUE(Content::list_uploads(storage, 2, 10).items.empty());
}

TEST(UploadServiceTest, DeletesByBasenameOnly) {
    EXPECT_TRUE(Content::is_upload_name("a.png"));
    for (const char* bad : {"", "a/b.png", "..", "a\\b.png"})
        EXPECT_FALSE(Content::is_upload_name(bad)) << bad;

    FakeStorage storage;
    storage.objects["posts/a.png"] = kPng;
    Content::delete_upload(storage, "a.png");
    EXPECT_TRUE(storage.objects.empty());
    EXPECT_THROW(Content::delete_upload(storage, "a.png"), Repositories::NotFoundError);
}

TEST(UploadServiceTest, ServesOnlyImagesUnderPosts) {
    EXPECT_EQ(Content::servable_type("posts/a.webp"), "image/webp");
    for (const char* bad : {"", "a.png", "other/a.png", "posts/../a.png", "posts\\a.png", "posts/a.svg", "posts/a"})
        EXPECT_FALSE(Content::servable_type(bad).has_value()) << bad;

    FakeStorage storage;
    EXPECT_THROW(Content::read_upload(storage, "posts/a.png"), Repositories::NotFoundError);
}

}  // namespace
