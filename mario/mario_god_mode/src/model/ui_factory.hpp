/**
	- Какому паттерну проектирования соответствует UIFactory?
	- В каких случаях используется этот паттернн проектирования?
*/

#pragma once

#include <memory>

#include "game.hpp"
#include "game_map.hpp"
#include "mario.hpp"

namespace reo {
	class BoxContent;
	class UIFactory {
		protected:
			Game* game = nullptr;
			
		protected:
			UIFactory(Game* game) : game(game) {}

		public:
			virtual void clear_data() = 0;
			virtual void create_box(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_enemy(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_flying_enemy(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_jumping_enemy(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_floating_platform(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_full_box(
				const Coord& top_left, const int width, const int height,
				std::unique_ptr<BoxContent> content) = 0;
			virtual void create_mario(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_money(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_god_mode_power_up(
				const Coord& top_left, const int width, const int height,
				const int duration_ms) = 0;
			virtual void create_water_walking_power_up(
				const Coord& top_left, const int width, const int height,
				const int duration_ms) = 0;
			virtual void create_ship(
				const Coord& top_left, const int width, const int height) = 0;
			virtual GameMap* get_game_map(const int height, const int width) = 0;
			virtual Mario* get_mario() = 0;
	};
}
