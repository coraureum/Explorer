#include "FileSystemManager.hpp"
#include <fstream>
#include <array>

std::vector<FileEntry> FileSystemManager::getDirectory(const fs::path& directory) const {
    std::vector<FileEntry> results;
    std::error_code ec;

    if (!fs::exists(directory, ec) || !fs::is_directory(directory, ec)) {
        return results;
    }

    auto options = fs::directory_options::skip_permission_denied;
    for (const auto& item : fs::directory_iterator(directory, ec)) {
        FileEntry entry;
        entry.full_path = item.path();
        entry.name = item.path().filename().string();
        entry.is_directory=item.is_directory(ec);
        entry.modification_time=item.last_write_time(ec);
        if (!entry.is_directory) {
            entry.extension=item.path().extension().string();
            entry.byte_size=item.file_size(ec);
            if (entry.byte_size>=4) {
                entry.is_crypto=verifyCryptographicSignature(entry.full_path);
            }
        }
        results.push_back(std::move(entry));
    }
    return results;
}