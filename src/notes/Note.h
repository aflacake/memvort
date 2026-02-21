#pragma once
#include <string>

namespace Memvort {

struct Note {
    std::string title;
    std::string content;
    std::vector<std::string> tags; // Phase 2
};

}