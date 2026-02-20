#pragma once
#include <FL/Fl_Text_Editor.H>
#include <FL/Fl_Text_Buffer.H>

namespace Memvort {

class Editor : public Fl_Text_Editor {
public:
    Editor(int x, int y, int w, int h);

    const char* getText() const;
    void setText(const char* text);

private:
    Fl_Text_Buffer buffer;
};

}