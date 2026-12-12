#include "gtest/gtest.h"
#include <fstream>
#include "fs/FileSystemManager.hpp"

class FileSystemTest : public ::testing::Test {
protected:
    fs::path temp_dir;
    void SetUp() override {
        temp_dir = fs::temp_directory_path() / "secure_explorer_test";
        fs::remove_all(temp_dir);
        fs::create_directories(temp_dir);
    }
    void TearDown() override {
        fs::remove_all(temp_dir);
    }
};

TEST_F(FileSystemTest, ListFilesAndDirectoriesCorrectly) {
    fs::create_directories(temp_dir/"Subfolder");
    std::ofstream(temp_dir / "note.txt") << "Hello, World!";
    FileSystemManager manager;
    auto items = manager.getDirectory(temp_dir);
    ASSERT_EQ(items.size(), 2);
}

TEST_F(FileSystemTest, DetectionMagicEncryptedBytes) {
    fs::path vault = temp_dir / "vault.enc";
    std::ofstream(vault, std::ios::binary) << "MTENdata_encrypted";

    fs::path normal = temp_dir / "common.txt";
    std::ofstream(normal, std::ios::binary) << "COMMON_TEXT";

    FileSystemManager manager;
    EXPECT_TRUE(manager.verifyCryptographicSignature(vault));
    EXPECT_FALSE(manager.verifyCryptographicSignature(normal));
}

TEST_F(FileSystemTest, IgnoreInexistentNoCrash) {
    FileSystemManager manager;
    auto items = manager.getDirectory("no/existent/directory/12345");
    EXPECT_TRUE(items.empty());
}