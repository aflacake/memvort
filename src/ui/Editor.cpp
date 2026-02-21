#include "Editor.h"
#include <string>
#include <cstring>
#include <sstream>
#include <FL/fl_ask.H>

namespace Memvort {

Editor::Editor(int x, int y, int w, int h)
    : Fl_Text_Editor(x, y, w, h)
{
    buffer.text("");
    this->Fl_Text_Editor::buffer(&buffer);
}

const char* Editor::getText() const {
    return buffer.text();
}

void Editor::setText(const char* text) {
    buffer.text(text);
}

void Editor::searchText(const char* keyword) {
    if (!keyword || strlen(keyword) == 0) {
        fl_alert("Please enter a search keyword.");
        return;
    }

    buffer.unselect();
    const char* text = buffer.text();
    int count = 0;
    const char* pos = text;

    while ((pos = strstr(pos, keyword)) != nullptr) {
        int start = pos - text;
        int end = start + strlen(keyword);
        buffer.select(start, end);
        count++;
        pos += strlen(keyword);
    }

    if (count == 0) {
        fl_alert("No matches found.");
        searchCount = 0;
    } else {
        lastSearch = keyword;
        lastPos = 0;
        searchCount = count;   // simpan jumlah hasil
        std::string msg = "Found " + std::to_string(count) + " matches.";
        fl_alert(msg.c_str());
    }
}

void Editor::findNext() {
    if (lastSearch.empty()) {
        fl_alert("No previous search.");
        return;
    }

    const char* text = buffer.text();
    const char* pos = strstr(text + lastPos + 1, lastSearch.c_str());
    if (!pos) {
        fl_alert("No more matches.");
        return;
    }

    int start = pos - text;
    int end = start + lastSearch.size();
    buffer.unselect();
    buffer.select(start, end);
    lastPos = start;
}

Editor::~Editor() {
    // kosong
}

}