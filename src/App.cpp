#include "App.h"

namespace Memvort {

int App::run(int argc, char** argv) {
    Fl::scheme("gtk+");

    MainWindow window(800, 600, "Memvort - Smart Notes");
    window.show(argc, argv);

    return Fl::run();
}

}