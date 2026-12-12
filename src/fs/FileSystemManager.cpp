#include "FileSystemManager.hpp"
#include <fstream>
#include <array>

FileSystemManager::FileSystemManager (const fs::path& starting_directory) {
    std::error_code ec;
    if (fs::exists(starting_directory, ec) && fs::is_directory(starting_directory, ec)) {
        starting_directory_ = fs::canonical(starting_directory, ec);
    } else {
        current_directory_ = "/";
    }
}

bool FileSystemManager::navegateTo(const fs::path& new_directory) {
    std::error_code ec;
    if (!fs::exists(new_directory, ec) || !fs::is_directory(new_directory, ec)) {
        return false;
    }
    fs::path destiny = fs::canonical(new_directory, ec);
    if (ec || destiny == current_directory_) return false;

    history_retrocede_.push_back(current_directory_);
    history_advance_.clear(); // once a new path is opened, it clears the history of advance
}
std::vector<FileEntry> FileSystemManager::getDirectory(const fs::path& directory) const {
    std::vector<FileEntry> results;
    std::error_code ec;

    if (!fs::exists(directory, ec) || !fs::is_directory(directory, ec)) {
        return results;
    }

    auto options = fs::directory_options::skip_permission_denied;
    for (const auto& item : fs::directory_iterator(directory, options, ec)) {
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

bool FileSystemManager::verifyCryptographicSignature(const fs::path& file) const {
    std::ifstream file_token(file, std::ios::binary);
    if (!file_token.is_open()) return false;
    std::array<char, 4> magic{};
    file_token.read(magic.data(), 4);
    if (file_token.gcount() != 4) return false;
    return magic[0] == 'M' && magic[1] == 'T' && magic[2] == 'E' && magic[3] == 'N';
}
