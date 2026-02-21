#pragma once
#include <FL/Fl.H>
#include "ui/MainWindow.h"
#include "storage/FileStorage.h"

namespace Memvort {

class App {
public:
    int run(int argc, char** argv);
	static const std::string NOTES_DIR;
};

}