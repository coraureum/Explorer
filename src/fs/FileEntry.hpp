#pragma once
#include <filesystem>
#include <string>
#include <cstdint>

namespace fs = std::filesystem;

struct FileEntry {
    fs::path full_path;
    std::string name;
    std::string extension;
    uintmax_t byte_size = 0;
    bool is_directory = false;
    bool is_crypto = false;
    fs::file_time_type modification_time;
};

struct VolumeInfo {
    std::string name;
    fs::path mount_point;
    uintmax_t total_capacity = 0;
    uintmax_t free_space = 0;
};