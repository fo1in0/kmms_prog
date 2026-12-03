#include "linux_control_settings.hpp"

#include <ncurses.h>

using reo::LinuxControlSettings;

LinuxControlSettings::LinuxControlSettings(const int height, const int width)
: height(height), width(width) {}

void LinuxControlSettings::init() {
	/*initscr();
	curs_set(0);
	noecho();
	nodelay(stdscr, TRUE);

	getmaxyx(stdscr, height, width);*/
	
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);	
	
	curs_set(0);
}

void LinuxControlSettings::set_cursor_start_position() {
	move(0, 0);
}

bool LinuxControlSettings::prepare_frame() {
	int rows = 0;
	int columns = 0;
	getmaxyx(stdscr, rows, columns);

	if (rows < height || columns < width) {
		is_too_small = true;
		erase();
		mvprintw(0, 0, "Terminal is too small: need %dx%d, have %dx%d",
			width, height, columns, rows);
		refresh();
		return false;
	}

	if (is_too_small) {
		is_too_small = false;
		erase();
	}
	return true;
}

void LinuxControlSettings::finish() {
	endwin();
}
