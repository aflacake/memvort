#pragma once
#include <FL/Fl_Window.H>
#include "Editor.h"

namespace Memvort {

class MainWindow : public Fl_Window {
public:
    MainWindow(int w, int h, const char* title);

private:
    Editor editor;
};

}