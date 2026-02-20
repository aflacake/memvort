#include "Editor.h"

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

}