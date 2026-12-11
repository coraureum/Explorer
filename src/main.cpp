#include <iostream>
#include "fs/FileSystemManager.hpp"

int main() {
    FileSystemManager fs_manager;
    fs::path home = std::getenv("HOME");
    std::cout << "LISTING DIRECTORY HOME: " << home << std::endl;
    for (const auto& item : fs_manager.getDirectory(home)) {
        std::cout << (item.is_directory? "[DIR]" : "[FILE]") << item.name << " (" << item.byte_size <<"bytes)\n";
    }
    return 0;
}