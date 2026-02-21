#pragma once
#include <string>
#include <vector>

namespace Memvort {

class FileStorage {
public:
    static void save(const std::string& path, const std::string& data);
	static void autosave(const std::string& content);
    static std::string load(const std::string& path);
	static std::vector<std::string> search(const std::string& keyword);
};

}