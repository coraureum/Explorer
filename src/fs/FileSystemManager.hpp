#pragma once
#include "FileEntry.hpp"
#include <vector>

class FileSystemManager {
public:
    FileSystemManager() = default;
    std::vector<FileEntry> getDirectory(const fs::path& path) const;
    bool verifyCryptographicSignature(const fs::path& file) const;
};