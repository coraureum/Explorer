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

TEST_F(FileSystemTest, HistoryNavegationRetrocedeAndAdvance) {
    fs::path folderA = temp_dir / "A";
    fs::path folderB = temp_dir / "B";
    fs::create_directory(folderA);
    fs::create_directory(folderB);

    FileSystemManager manager(temp_dir);
    EXPECT_FALSE(manager.abletoReturn());

    EXPECT_TRUE(manager.navegateTo(folderA));
    EXPECT_TRUE(manager.navegateTo(folderB));
    EXPECT_EQ(manager.getCurrentDirectory(), fs::canonical(folderB));

    EXPECT_TRUE(manager.advance());
    EXPECT_EQ(manager.getCurrentDirectory(), fs::canonical(folderA));
}

TEST_F(FileSystemTest, CrudOverwritingProtection) {
    FileSystemManager manager;

    //create folder
    EXPECT_TRUE(manager.createFolder("Documents"));
    fs::path doc_path = temp_dir / "Documents";
    EXPECT_TRUE(fs::exists(doc_path));

    //second file name colision test
    fs::path another_path = temp_dir / "Photos";
    fs::create_directory(another_path);

    //renaming existing file
    EXPECT_FALSE(manager.rename(doc_path, "Photos"));

    //correct renaming
    EXPECT_TRUE(manager.rename(doc_path, "Files"));
    EXPECT_TRUE(fs::exists(temp_dir/"Files"));

    //expectations on removal
    EXPECT_TRUE(manager.remove(temp_dir/"Files"));
    EXPECT_FALSE(fs::exists(temp_dir/"Files"));
}