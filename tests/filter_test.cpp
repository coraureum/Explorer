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
        };
    }
};