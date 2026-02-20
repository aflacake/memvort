#pragma once
#include <string>

namespace Memvort {

class FileStorage {
public:
    static bool save(const std::string& path, const std::string& data);
    static std::string load(const std::string& path);
};

}