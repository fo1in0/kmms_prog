/**
	Игровой цикл - это обощённое представление потока событий, происходящих в игре.

	Игровой цикл:
		1. Установка параметров игры
		2. Получение пользовательского ввода
		3. Обновление внутреннего состояния игры
		4. Обновление изображения на экране
		5. Проверка того, не окончена ли игра

		*** Если игра не окончена, то возвращаемся в пункт № 2.

		6. Завершение
		
	- Какие архитектурные принципы применены при реализации игры?
	
	- На основе какого приципа ООП построен алгоритм игры?
	- Какими элементами языка С++ реализуется этот принцип?
	- Приведите примеры кода, отображающие этот прицип.
*/
#include <thread>

#include "app_factory.hpp"
#include "first_level.hpp"
#include "game.hpp"
#include "game_level.hpp"
#include "game_map.hpp"
#include "keyboard.hpp"
#include "mario.hpp"
#include "os_control_settings.hpp"
#include "ui_factory.hpp"

#ifdef WINDOWS_CONSOLE
	#include "windows_app_factory.hpp"
#elif defined(LINUX_CONSOLE)
	#include "linux_app_factory.hpp"
#elif defined(QT_GAME)
	#include "qt_app_factory.hpp"
#endif

int main(int argc, char* argv[]) {
	// Установка параметров игры
	using namespace std::chrono_literals;
	
	reo::AppFactory* app_factory = nullptr;
	#ifdef WINDOWS_CONSOLE
		app_factory = new reo::WindowsAppFactory();
	#elif defined(LINUX_CONSOLE)
		app_factory = new reo::LinuxAppFactory();
	#elif defined(QT_GAME)
		app_factory = new reo::QtAppFactory(argc, argv);
	#endif
	
	const int map_height = 30;
	// Верхняя строка воды на карте (см. QtGameMap и ConsoleGameMap).
	const int water_top = map_height - 3;
	const int map_weight = app_factory->get_map_width();
	auto frame_delay = app_factory->get_frame_delay();
	
	reo::OSControlSettings* control_settings
		= app_factory->create_control_settings(map_height, map_weight);
	reo::KeyBoard* keyboard = app_factory->create_keyboard();
	
	control_settings->init();
	keyboard->on();
	
	reo::Game game(map_height, water_top);
	reo::UIFactory* ui_factory = app_factory->create_ui_factory(&game);
	reo::GameMap* game_map = ui_factory->get_game_map(map_height, map_weight);
	reo::GameLevel* game_level = new reo::FirstLevel(ui_factory);
	reo::Mario* mario = ui_factory->get_mario();
	
	reo::UserInput user_input;
	do {
		if (!control_settings->prepare_frame()) {
			keyboard->off();
			std::this_thread::sleep_for(frame_delay);
			continue;
		}
		
		// Получение пользовательского ввода	
		user_input = keyboard->get_user_input();
		switch (user_input) {
			case reo::UserInput::MAP_LEFT:
				mario->turn_left();
				mario->move_map_left();
				if (!game.check_static_collisions(mario)) {
					game.move_map_left();
				}
				mario->move_map_right();
				break;
			case reo::UserInput::MAP_RIGHT:
				mario->turn_right();
				mario->move_map_right();
				if (!game.check_static_collisions(mario)) {
					game.move_map_right();
				}
				mario->move_map_left();
				break;
			case reo::UserInput::MARIO_JUMP:
				mario->jump();
				break;
			case reo::UserInput::EXIT:
				game.finish();
				break;
		}
		
		// Обновление внутреннего состояния игры

		game.move_objs_horizontally();
		game.check_horizontally_static_collisions();

		game.move_objs_vertically();

		game.check_mario_enemy_collision();
		game.check_mario_money_collision();
		game.check_mario_shield_collision();
		game.check_mario_water_shield_collision();
		game.check_mario_full_box_collision();
		game.return_immortal_mario_to_top();
		game.check_vertically_static_collisions();

		if (
			game_map->is_below_map(mario->get_top())
			|| !mario->is_active()
		) {
			keyboard->off();
			keyboard->on();
			game_level->restart();
			game.start_level();
			mario = ui_factory->get_mario();
			std::this_thread::sleep_for(1000ms);
		}
		
		if (game.is_level_end()) {
			if (!game_level->is_final()) {
				game_level = game_level->get_next();
				mario = ui_factory->get_mario();
				std::this_thread::sleep_for(1000ms);
				keyboard->off();
				keyboard->on();
				game.start_level();
			} else {
				game.finish();
			}
		}
		
		// Обновление изображения на экране
		game_map->refresh();
		control_settings->set_cursor_start_position();
		game_map->show();
		std::this_thread::sleep_for(frame_delay);
	} while (
		/* Проверка того, не окончена ли игра */ 
		!game.is_finished()
	);
	
	// Завершение
	control_settings->finish();
}