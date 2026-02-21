#include "MainWindow.h"
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Menu_Item.H>
#include <FL/Enumerations.H>
#include <FL/Fl_Menu_Item.H>
#include <FL/Fl_Native_File_Chooser.H>
#include "../storage/FileStorage.h"
#include <filesystem>

namespace Memvort {
static void search_cb(Fl_Widget*, void* win) {
    auto* mw = static_cast<MainWindow*>(win);
    const char* keyword = fl_input("Enter search keyword:");
    if (keyword) {
        mw->editor.searchText(keyword);
        mw->setStatus(("Search: " + std::string(keyword)).c_str());

        if (mw->editor.searchCount > 1) {
            mw->menu->mode(mw->findNextItem, FL_MENU_TOGGLE);
        } else {
            mw->menu->mode(mw->findNextItem, FL_MENU_INACTIVE);
        }
    }
}

MainWindow::MainWindow(int w, int h, const char* title)
    : Fl_Window(w, h, title),
      editor(10, 40, w - 20, h - 70)
{
    menu = new Fl_Menu_Bar(0, 0, w, 30);
	menu->add("File/Open", FL_CTRL + 'o', [](Fl_Widget*, void* win) {
		auto* mw = static_cast<MainWindow*>(win);
		Fl_Native_File_Chooser chooser;
		chooser.title("Open Note");
		chooser.type(Fl_Native_File_Chooser::BROWSE_FILE);
		chooser.directory("data/notes");
		if (chooser.show() == 0) {
			std::string data = FileStorage::load(chooser.filename());
			mw->editor.setText(data.c_str());
			mw->setStatus("Opened", false);
		}
	}, this);

    menu->add("File/Save", FL_CTRL + 's', [](Fl_Widget*, void* win) {
		auto* mw = static_cast<MainWindow*>(win);
		if (mw->currentFile.empty()) {
			Fl_Native_File_Chooser chooser;
			chooser.title("Save As");
			chooser.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
			chooser.directory("data/notes");
			if (chooser.show() == 0) {
				mw->currentFile = chooser.filename();
			}
		}
		if (!mw->currentFile.empty()) {
			std::filesystem::create_directories("data/notes");
			FileStorage::save(mw->currentFile, mw->editor.getText());
			mw->setStatus(("Saved " + mw->currentFile).c_str(), true);

			std::string content = mw->editor.getText();
			std::istringstream iss(content);
			std::string word;
			std::string tagMsg = "Tags: ";
			while (iss >> word) {
				if (!word.empty() && word[0] == '#') tagMsg += word + " ";
			}
			if (tagMsg != "Tags: ") {
				mw->setStatus(tagMsg.c_str());
			}
		}
	}, this);
	
	menu->add("File/Save As", FL_CTRL + FL_SHIFT + 's', [](Fl_Widget*, void* win) {
		auto* mw = static_cast<MainWindow*>(win);
		Fl_Native_File_Chooser chooser;
		chooser.title("Save As");
		chooser.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
		chooser.directory("data/notes");
		if (chooser.show() == 0) {
			FileStorage::save(chooser.filename(), mw->editor.getText());
			mw->setStatus("Saved As", true);
		}
	}, this);

	menu->add("Edit/Search", FL_CTRL + '\\', search_cb, this);
	findNextItem = menu->add("Edit/Find Next", FL_F + 3, [](Fl_Widget*, void* win) {
		auto* mw = static_cast<MainWindow*>(win);
		mw->editor.findNext();
	}, this);

    statusBar = new Fl_Box(FL_FLAT_BOX, 10, h - 25, w - 20, 20, "");
    statusBar->labelfont(FL_HELVETICA);
    statusBar->labelsize(12);
    statusBar->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    end();
}

void MainWindow::setStatus(const char* msg, bool withTime) {
    std::string label = msg;
    if (withTime) {
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        char buf[32];
        strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&now));
        label += " at ";
        label += buf;
        label += " (#" + std::to_string(++saveCount) + ")";
    }
    statusBar->label(label.c_str());
    statusBar->redraw();
}

}
