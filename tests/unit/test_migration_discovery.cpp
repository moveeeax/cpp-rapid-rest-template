/**
 * @file test_migration_discovery.cpp
 * @brief Which files the runner picks up. With no database every file is
 *        pending, so list_pending() is the discovery itself.
 */

#include <filesystem>
#include <fstream>
#include <stdexcept>

#include <gtest/gtest.h>

#include "platform/db/Migrations.hpp"

namespace {

namespace fs = std::filesystem;

class MigrationDiscovery : public ::testing::Test {
protected:
    fs::path root = fs::temp_directory_path() / "migration_discovery_test";

    void SetUp() override {
        fs::remove_all(root);
        fs::create_directories(root);
    }
    void TearDown() override { fs::remove_all(root); }

    void add(const std::string& path) {
        fs::create_directories((root / path).parent_path());
        std::ofstream(root / path) << "SELECT 1;";
    }
};

TEST_F(MigrationDiscovery, ReadsTheRootAndEveryModuleInVersionOrder) {
    add("001_core.sql");
    add("modules/blog/002_posts.sql");
    add("003_more.sql");
    add("seeds/004_demo.sql");

    const auto files = Migrations::MigrationRunner::list_pending(root.string());
    ASSERT_EQ(files.size(), 3U);
    EXPECT_EQ(files[0].version, 1);
    EXPECT_EQ(files[1].name, "002_posts.sql");
    EXPECT_EQ(files[2].version, 3);
}

TEST_F(MigrationDiscovery, RefusesTwoFilesWithOneVersion) {
    add("001_core.sql");
    add("modules/blog/001_posts.sql");
    EXPECT_THROW(Migrations::MigrationRunner::list_pending(root.string()), std::runtime_error);
}

}  // namespace
