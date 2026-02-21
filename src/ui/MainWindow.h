#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Menu_Bar.H>
#include "Editor.h"
#include <string>

namespace Memvort {

class MainWindow : public Fl_Window {
public:
    MainWindow(int w, int h, const char* title);

    Editor editor;
    Fl_Box* statusBar;
	Fl_Menu_Bar* menu;
	int findNextItem;

	
	std::string currentFile;
	
	void setStatus(const char* msg, bool withTime = false);
	int saveCount = 0;
};

}
