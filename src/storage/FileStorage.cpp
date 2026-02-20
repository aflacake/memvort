#include "FileStorage.h"
#include <fstream>
#include <sstream>

namespace Memvort {

bool FileStorage::save(const std::string& path, const std::string& data) {
    std::ofstream file(path);
    if (!file) return false;
    file << data;
    return true;
}

std::string FileStorage::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

}