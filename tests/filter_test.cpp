//
// Created by Mac on 19/12/26.
//
#include <gtest/gtest.h>
#include "filter/FileFilter.hpp"
class FileFilterTest : public::texting::Test {
protected:
    std::vector<FileEntry> mock_files;
    void SetUp() override{
        mock_files ={
            {"/a/.DS_Store", ".DS_Store", "", 4096, false, false, {}},
            {"/a/Photos", "Photos", "", 0, true, false, {}},
            {"/a/file.pdf", "file.pdf", ".pdf", 5000, false, false, {}},
            {"/a/passwords.enc", "passwords.enc", ".enc", 1024, false, true, {}},
            {"/a/video.mp4", "video.mp4", ".mp4", 50000000, false, false, {}}
        };
    }
};