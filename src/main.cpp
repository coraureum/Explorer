#include <iostream>
#include "fs/FileSystemManager.hpp"

int main() {
    FileSystemManager manager;
    std::cout << "DETECTED VOLUMES" << std::endl;
    for (const auto& vol : manager.getVolumes()) {
        double free_gbs = static_cast<double>(vol.free_space) / (1024 * 1024 * 1024);
        std::cout << vol.name << " (" << vol.mount_point << ") - " << free_gbs << "Free Gigabytes\n";
    }
    return 0;
}