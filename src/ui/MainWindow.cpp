#include "MainWindow.h"

namespace Memvort {

MainWindow::MainWindow(int w, int h, const char* title)
    : Fl_Window(w, h, title),
      editor(10, 10, w - 20, h - 20)
{
    end();
}

}