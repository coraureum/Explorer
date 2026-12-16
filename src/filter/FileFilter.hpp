//
// Created by Mac on 14/12/26.
//
#pragma once
#include "FilterCriteria.hpp"
#include "fs/FileEntry.hpp"
#include <vector>

class FileFilter {
public:
    static std::vector<FileEntry> filter(const std::vector<FileEntry>& entries,
        const FilterCriteria& criteria
        );


    static void orderbycriteria(
        std::vector<FileEntry>& entries,
        CriteriaForOrdering criteria,
        bool ascendant = true
        );

private:
    static bool hasCaseInsensitive(const std::string& text, const std::string& search);
    static std::string toLowercase(const std::string& str);
};