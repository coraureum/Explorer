#pragma once
#include <string>
#include <optional>
#include <cstdint>
#include <filesystem>

namespace fs = std::filesystem;

enum class FilterCryptography {
    All,
    OnlyCryptographed,
    OnlyExposed
};

enum class OrderCriteria {
    Name,
    Size,
    ModificationData
};

struct FilterCriteria {
    std::optional<std::string> text_search; //case insensitive
    std::optional<std::string> extension;
    std::optional<uintmax_t> minimum_bytes_size;
    std::optional<uintmax_t> maximum_bytes_size;
    std::optional<fs::file_time_type> modified_after;
    FilterCryptography status_crypto = FilterCryptography::All;
    bool ignore_hidden_files = true;
};
