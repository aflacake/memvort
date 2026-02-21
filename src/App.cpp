#include "App.h"
#include "ui/MainWindow.h"
#include "storage/FileStorage.h"
#include "utils/Config.h"
#include <filesystem>
#include <FL/Fl.H>
#include <windows.h>
#include <FL/x.H>


namespace Memvort {
const std::string App::NOTES_DIR = "data/notes/";

static void autosave_cb(void* win) {
    auto* mw = static_cast<MainWindow*>(win);
    std::filesystem::create_directories("data/notes");
    FileStorage::save("data/notes/autosave.txt", mw->editor.getText());
    mw->setStatus("Auto-saved to autosave.txt");
    Fl::repeat_timeout(Config::AUTO_SAVE_INTERVAL_MS / 1000.0, autosave_cb, win);
}

int App::run(int argc, char** argv) {
    Fl::scheme("gtk+");

    MainWindow window(800, 600, "Memvort - Smart Notes");
    window.show(argc, argv);
	
	// .ico
	HICON hIcon = (HICON)LoadImage(
		NULL,
		"assets/icon.ico",
		IMAGE_ICON,
		32, 32,
		LR_LOADFROMFILE | LR_DEFAULTSIZE
	);

	if (hIcon) {
		SendMessage((HWND)fl_xid(&window), WM_SETICON, ICON_BIG, (LPARAM)hIcon);
		SendMessage((HWND)fl_xid(&window), WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
	}
	
    std::string content = "...";
    FileStorage::autosave(content);
    Fl::add_timeout(Config::AUTO_SAVE_INTERVAL_MS / 1000.0, autosave_cb, &window);

    return Fl::run();
}
}
