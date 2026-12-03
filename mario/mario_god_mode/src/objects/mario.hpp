#pragma once

#include <memory>
#include <vector>

#include "moving_collisionable.hpp"
#include "perk.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace reo {
	class Enemy;
	class FlyingEnemy;
	class FloatingPlatform;
	class FullBox;
	class GodModePowerUp;
	class JumpingEnemy;
	class Money;
	class WaterWalkingPowerUp;

	class Mario : public MovingCollisionable {
		public:
			// Бонус бессмертия может действовать до конца уровня.
			static constexpr int FOREVER = -1;

		private:
			std::vector<std::unique_ptr<Perk>> perks_;
			bool is_facing_right_ = true;
			int water_top_ = -1;

		public:
			Mario(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			void add_perk(std::unique_ptr<Perk> perk);
			bool is_immortal() const noexcept;
			bool can_walk_on_water() const noexcept;
			void set_water_top(const int water_top) noexcept;

			// Физика Марио сама учитывает полиморфные свойства активных перков.
			void jump() noexcept;
			void move_vertically() noexcept override;
			void return_to_top() noexcept;
			bool is_stomping_enemy() const noexcept;

			void kill() noexcept override;

			// Направление взгляда нужно только для отображения.
			void turn_left() noexcept;
			void turn_right() noexcept;
			bool is_facing_right() const noexcept;

			void move_map_left() noexcept;
			void move_map_right() noexcept;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

			// Отдельная обработка столкновения Марио с каждым видом объекта.
			// Game вызывает нужную перегрузку для объектов соответствующего вида.
			void process_enemy_collision(Collisionable*) noexcept;


			void process_collision(JumpingEnemy&) noexcept;
			void process_collision(FlyingEnemy&) noexcept;
			void process_collision(Money&) noexcept;
			void process_collision(FullBox&) noexcept;
			void process_collision(FloatingPlatform&) noexcept;
			void process_collision(GodModePowerUp&) noexcept;
			void process_collision(WaterWalkingPowerUp&) noexcept;

			

		private:
			// Общая реакция на врага: сверху Марио убивает врага, иначе гибнет сам.
			void fight_enemy(Collisionable& enemy) noexcept;
	};
}
