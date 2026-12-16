#include "FileFilter.hpp"
#include <algorithm>
#include <ranges>
#include <cctype>

std::string FileFilter::toLowerCase(const std::string& str) {
    std::string result = str;
    std::ranges::transform(result, result.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
}

bool FileFilter::hasCaseInsensitive(const std::string& text, const std::string& search) {
    if (search.empty()) return true;
    return toLowerCase(text).find(toLowerCase(search)) != std::string::npos;
}

std::vector<FileEntry> FileFilter::filter(
    const std::vector<FileEntry>& entries,
    const FilterCriteria& criteria) {
    auto praedicatum = [&](const FileEntry& item)-> bool {
        if (criteria.ignore_hidden_files && !item.name.empty() && item.name == '.') {
            return false;
            
        }
    }
}