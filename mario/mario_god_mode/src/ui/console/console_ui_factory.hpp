#pragma once

#include "console_box.hpp"
#include "console_enemy.hpp"
#include "console_flying_enemy.hpp"
#include "console_jumping_enemy.hpp"
#include "console_floating_platform.hpp"
#include "console_full_box.hpp"
#include "console_game_map.hpp"
#include "console_mario.hpp"
#include "console_money.hpp"
#include "console_power_up.hpp"
#include "console_ship.hpp"
#include "ui_factory.hpp"

namespace reo {
	class ConsoleUIFactory : public UIFactory {
		private:
			ConsoleGameMap* game_map = nullptr;
			std::vector<ConsoleBox*> boxes;
			std::vector<ConsoleFullBox*> full_boxes;
			std::vector<ConsoleShip*> ships;
			ConsoleMario* mario = nullptr;
			std::vector<ConsoleEnemy*> enemies;
			std::vector<ConsoleFlyingEnemy*> flying_enemies;
			std::vector<ConsoleJumpingEnemy*> jumping_enemies;
			std::vector<ConsoleFloatingPlatform*> floating_platforms;
			std::vector<ConsoleMoney*> moneys;
			std::vector<ConsoleUIObject*> power_ups;

		public:
			ConsoleUIFactory(Game* game);
			
			void clear_data() override;
			void create_box(
				const Coord& top_left, const int width, const int height
			) override;
			void create_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_flying_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_jumping_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_floating_platform(
				const Coord& top_left, const int width, const int height
			) override;
			void create_full_box(
				const Coord& top_left, const int width, const int height,
				std::unique_ptr<BoxContent> content
			) override;
			void create_mario(
				const Coord& top_left, const int width, const int height
			) override;
			void create_money(
				const Coord& top_left, const int width, const int height
			) override;
			void create_god_mode_power_up(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			) override;
			void create_water_walking_power_up(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			) override;
			void create_ship(
				const Coord& top_left, const int width, const int height
			) override;
			GameMap* get_game_map(const int height, const int width) override;
			Mario* get_mario() override;
	};
}
