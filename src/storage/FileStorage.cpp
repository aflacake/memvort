#include "FileStorage.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>

namespace Memvort {

void FileStorage::save(const std::string& path, const std::string& content) {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());

    std::ofstream ofs(path);
    if (!ofs) {
        throw std::runtime_error("Failed to open file for saving: " + path);
    }
    ofs << content;
    ofs.close();
}

void FileStorage::autosave(const std::string& content) {
    std::string autosavePath = "data/notes/autosave.txt";
    if (std::filesystem::current_path().string().find("build") != std::string::npos) {
        autosavePath = "../data/notes/autosave.txt";
    }
    save(autosavePath, content);
}

std::string FileStorage::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::vector<std::string> FileStorage::search(const std::string& keyword) {
    std::vector<std::string> results;
    for (const auto& entry : std::filesystem::directory_iterator("data/notes")) {
        std::string data = load(entry.path().string());
        if (data.find(keyword) != std::string::npos) {
            results.push_back(entry.path().filename().string());
        }
    }
    return results;
}

}