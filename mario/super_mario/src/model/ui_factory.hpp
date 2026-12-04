/**
	- Какому паттерну проектирования соответствует UIFactory?
	- В каких случаях используется этот паттернн проектирования?
*/

#pragma once

#include "bonus_type.hpp"
#include "game.hpp"
#include "game_map.hpp"
#include "mario.hpp"

namespace biv {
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
				const BonusType content = BonusType::MONEY) = 0;
			virtual void create_mario(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_money(
				const Coord& top_left, const int width, const int height) = 0;
			virtual void create_power_up(
				const Coord& top_left, const int width, const int height,
				const BonusType type) = 0;
			virtual void create_ship(
				const Coord& top_left, const int width, const int height) = 0;
			virtual GameMap* get_game_map(const int height, const int width) = 0;
			virtual Mario* get_mario() = 0;
	};
}
