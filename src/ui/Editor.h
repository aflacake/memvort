#pragma once
#include <string>
#include <FL/Fl_Text_Editor.H>
#include <FL/Fl_Text_Buffer.H>

namespace Memvort {

class Editor : public Fl_Text_Editor {
public:
    Editor(int x, int y, int w, int h);
	
	~Editor();

    const char* getText() const;
    void setText(const char* text);
	
	void searchText(const char* keyword);
	
	void findNext();
	
	int searchCount = 0;

private:
    Fl_Text_Buffer buffer;
    std::string lastSearch;
    int lastPos = 0;
};

}