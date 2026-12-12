#pragma once
#include "FileEntry.hpp"
#include <vector>

class FileSystemManager {
public:
    explicit FileSystemManager(const fs::path& starting_directory = std::getenv("HOME"));
    //navegation and history
    bool navegateTo(const fs::path& new_directory);
    bool retrocede();
    bool advance();
    bool raiseLevel();
    fs::path getCurrentDirectory() const { return current_directory_;}
    bool abletoReturn() const {return !history_retrocede_.empty();}
    bool abletoAdvance() const{return !history_advance_.empty();}
    //listing and disks (macOS)
    std::vector<FileEntry> getCurrentDirectory() const;
    FileSystemManager() = default;
    std::vector<FileEntry> getDirectory(const fs::path& path) const;
    std::vector<VolumeInfo> getVolumes() const;
    //CRUD
    bool createFolder(const std::string& name) const;
    bool rename(const fs::path& origin, const std::string& new_name) const;
   bool remove(const fs::path& origin target) const;
    //safety
    bool verifyCryptographicSignature(const fs::path& file) const;
private:
    fs::path current_directory_;
    std::vector<fs::path> history_retrocede_;
    std::vector<fs::path> history_advance_;
};