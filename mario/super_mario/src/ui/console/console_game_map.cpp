#include "console_game_map.hpp"

#include <algorithm>
#include <cstdio>
#include <iostream>

#ifdef LINUX_CONSOLE
	#include <ncurses.h>
#elif defined(WINDOWS_CONSOLE)
	#ifndef NOMINMAX
		#define NOMINMAX
	#endif
	#include <windows.h>
#endif

using biv::ConsoleGameMap;

ConsoleGameMap::ConsoleGameMap(const int height, const int width) 
	: GameMap(height, width) {

	map = new char*[height];
	for (int i = 0; i < height; i++) {
		map[i] = new char[width + 1];
	}
		
	clear();
}

ConsoleGameMap::~ConsoleGameMap() {
	for (int i = 0; i < height; i++) {
		delete [] map[i];
	}
	delete [] map;
}

void ConsoleGameMap::add_obj(ConsoleUIObject* obj) {
	objs.push_back(obj);
}

void ConsoleGameMap::clear() noexcept {
	// Воздух
	for (int i = 0; i < width; i++) {
		map[0][i] = ' ';
	}
	map[0][width] = '\0';
	
	for (int i = 1; i < height - 3; i++) {
		std::sprintf(map[i], "%s", map[0]);
	}
	
	// Вода
	for (int i = 0; i < width; i++) {
		map[height - 3][i] = '~';
	}
	map[height - 3][width] = '\0';
	
	for (int i = height - 2; i < height; i++) {
		std::sprintf(map[i], "%s", map[height - 3]);
	}
}

void ConsoleGameMap::refresh() noexcept {
	clear();
	
	for (ConsoleUIObject* obj: objs) {
		int left = obj->get_left();
		int top = obj->get_top();
		int right = obj->get_right();
		int bottom = obj->get_bottom();
		
		char brush = obj->get_brush();
		
		for (int i = left; i < right; i++) {
			for (int j = top; j < bottom; j++) {
				if (is_on_map(i, j)) {
					map[j][i] = brush;
				}
			}
		}
	}
}

void ConsoleGameMap::remove_obj(ConsoleUIObject* obj) {
	objs.erase(std::remove(objs.begin(), objs.end(), obj), objs.end());
}

void ConsoleGameMap::remove_objs() {
	objs.clear();
}

// Показывается только та часть карты, которая помещается в окно консоли
// (слева по горизонтали, снизу по вертикали: Марио и вода всегда видны).
// Так карта не "ломается", если окно уже/ниже карты.
void ConsoleGameMap::show() const noexcept {
	int visible_width = width;
	int visible_height = height;

	#ifdef WINDOWS_CONSOLE
		HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
		CONSOLE_SCREEN_BUFFER_INFO info;
		if (GetConsoleScreenBufferInfo(handle, &info)) {
			// Последнюю колонку не трогаем, чтобы консоль не переносила строку.
			visible_width = std::min(width, info.srWindow.Right - info.srWindow.Left);
			visible_height = std::min(height, info.srWindow.Bottom - info.srWindow.Top + 1);
		}
		const int first_row = height - visible_height;

		for (int i = first_row; i < height; i++) {
			COORD coord;
			coord.X = 0;
			coord.Y = i - first_row;
			SetConsoleCursorPosition(handle, coord);
			std::cout.write(map[i], visible_width);
		}
		std::cout.flush();
	#elif defined(LINUX_CONSOLE)
		int rows = 0;
		int cols = 0;
		getmaxyx(stdscr, rows, cols);
		if (cols > 0) {
			visible_width = std::min(width, cols - 1);
		}
		if (rows > 0) {
			visible_height = std::min(height, rows);
		}
		const int first_row = height - visible_height;

		for (int i = first_row; i < height; i++) {
			move(i - first_row, 0); 
			addnstr(map[i], visible_width);
		}
		::refresh();
	#endif
}
