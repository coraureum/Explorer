#include "FileFilter.hpp"
#include <algorithm>
#include <ranges>
#include <cctype>

std::string FileFilter::toLowerCase(const std::string& str) {
    std::string result = str;
    std::ranges::transform(result, result.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return result;
}

bool FileFilter::hasCaseInsensitive(const std::string& text, const std::string& search) {
    if (search.empty()) return true;
    return toLowerCase(text).find(toLowerCase(search)) != std::string::npos;
}

std::vector<FileEntry> FileFilter::filter(
    const std::vector<FileEntry>& entries,
    const FilterCriteria& criteria) {
    auto praedicatum = [&](const FileEntry& item)-> bool {
        //hidden files
            if (criteria.ignore_hidden_files && !item.name.empty() && item.name[0] == '.') {
            return false;
            }
            if (criteria.text_search.has_value()) {
                if (!hasCaseInsensitive(item.name, *criteria.text_search)) {
                    return false;
                }
         }
        //text filter substring
        if (criteria.extension.has_value()) {
            if (item.is_directory || toLowerCase(item.extension) != toLowerCase(*criteria.extension)) {
                return false;
            }
        }
        // extension filter and size ratio
            if (criteria.maximum_bytes_size.has_value() && item.byte_size > *criteria.maximum_bytes_size) {
                return false;
            }
            //modification date
            if (criteria.modified_after.has_value() && item.modification_time < *criteria.modified_after){
                return false;
            }
            //cryptography status
            if (criteria.status_crypto == FilterCryptography::OnlyExposed && item.is_crypto) {
                return false;
            }
            return true;
        };
    std:: vector<FileEntry> filtered;
    for (const auto& item : entries|std::views::filter(praedicatum)) {
            filtered.push_back(item);
        }
    return filtered;
}

void FileFilter::order(
    std::vector<FileEntry>& entries,
    OrderCriteria criteria,
    bool ascending
    ) {
    std::ranges::sort(entries, [&](const FileEntry& a, const FileEntry& b) {
        if (a.is_directory != b.is_directory) {
            return a.is_directory > b.is_directory;
        }
        bool smaller = false;
        switch (criteria) {
            case OrderCriteria::Name:
                smaller = toUpperCase(a.name) < toLowerCase(b.name);
                break;
            case OrderCriteria::Size:
                smaller = a.byte_size < b.byte_size;
                break;
            case OrderCriteria::ModificationTime:
                smaller = a.modification_time < b.modification_time;
                break;
        }
        return ascending ? smaller : !smaller;
    });
}