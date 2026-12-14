#include "FileSystemManager.hpp"
#include <fstream>
#include <array>

FileSystemManager::FileSystemManager (const fs::path& starting_directory) {
    std::error_code ec;
    /*if (fs::exists(starting_directory, ec) && fs::is_directory(starting_directory, ec)) {
        starting_directory_ = fs::canonical(starting_directory, ec);
    } else {
        current_directory_ = "/";
    }
    */
    fs::path target = starting_directory;
    if (target.empty()) {
        if (const char* home = std::getenv("HOME")) {
            target = home;
        }
    }
    if (!target.empty() && fs::exists(target, ec) && fs::is_directory(target, ec)) {
        fs::path canonical_path = fs::canonical(target, ec);
        current_directory_ = ec ? "/" : canonical_path;
    }
    else {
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
    history_advance_.clear(); // once a new path is opened, it clears the history of "advance"
    current_directory_ = destiny;
    return true;
}
bool FileSystemManager::retrocede() {
    if (history_retrocede_.empty()) return false;
    history_advance_.push_back(current_directory_);
    current_directory_ = history_retrocede_.back();
    history_retrocede_.pop_back();
    return true;
}

bool FileSystemManager::advance() {
    if (history_advance_.empty()) return false;
    history_retrocede_.push_back(current_directory_);
    current_directory_ = history_advance_.back();
    history_advance_.pop_back();
    return true;
}

bool FileSystemManager::raiseLevel() {
    if (current_directory_.has_parent_path() && current_directory_ != current_directory_.parent_path()) {
        return navegateTo(current_directory_.parent_path());
    }
    return false;
}
std::vector<FileEntry> FileSystemManager::listCurrentDirectory() const {
    return getDirectory(current_directory_);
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
std::vector<VolumeInfo> FileSystemManager::getVolumes() const {
    std::vector<VolumeInfo> volumes;
    std::error_code ec;
    fs::space_info root = fs::space("/", ec);
    //root
    if (!ec) {
        volumes.push_back({"HD", "/", root.capacity, root.available});
    }
    //find external drives
    fs::path dir_volumes = "/Volumes";
    if (fs::exists(dir_volumes, ec)) {
        for (const auto& item : fs::directory_iterator(dir_volumes, fs::directory_options::skip_permission_denied, ec)) {
            //ignore symlink
            fs::space_info info = fs::space(item.path(), ec);
            if (!ec) {
                volumes.push_back({
                item.path().filename().string(),
                    item.path(),
                    info.capacity,
                    info.available
                });
            }
        }
    }
    return volumes;
}
bool FileSystemManager::createFolder(const std::string& name) const {
    if (name.empty()) return false;
    std::error_code ec;
    return fs::create_directories(current_directory_/name,ec);
}
bool FileSystemManager::rename(const fs::path& origin, const std::string& new_name) const {
  if (new_name.empty()) return false;
    std::error_code ec;
    fs::path destiny = origin.parent_path() / new_name;
    if (fs::exists(destiny, ec)) return false;
    fs::rename(origin, destiny, ec);
    return !ec;
}
bool FileSystemManager::remove(const fs::path& target) const {
    std::error_code ec;
    return fs::remove_all(target, ec) > 0;
}
bool FileSystemManager::verifyCryptographicSignature(const fs::path& file) const {
    std::ifstream file_token(file, std::ios::binary);
    if (!file_token.is_open()) return false;

    std::array<char, 4> magic{};
    file_token.read(magic.data(), 4);
    if (file_token.gcount() != 4) return false;

    return magic[0] == 'M' && magic[1] == 'T' && magic[2] == 'E' && magic[3] == 'N';
}
