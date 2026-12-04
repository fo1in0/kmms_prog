#pragma once

#include <memory>
#include <vector>

#include "moving_collisionable.hpp"
#include "perk.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace reo {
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
			bool is_falling() const noexcept override;

			void kill() noexcept override;

			// Направление взгляда нужно только для отображения.
			void turn_left() noexcept;
			void turn_right() noexcept;
			bool is_facing_right() const noexcept;

			void move_map_left() noexcept;
			void move_map_right() noexcept;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

			// Реакция Марио на столкновение с каждым видом объектов.
			// Марио меняет только своё состояние, данные берёт через Collisionable.
			void process_enemy_collision(Collisionable* enemy) noexcept;
			void process_money_collision(Collisionable* money) noexcept;
			void process_shield_collision(Collisionable* shield) noexcept;
			void process_water_shield_collision(Collisionable* water_shield) noexcept;
			void process_full_box_collision(Collisionable* full_box) noexcept;
	};
}
