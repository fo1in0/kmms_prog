#pragma once

#include <chrono>

#include "moving_collisionable.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace biv {
	class Mario : public MovingCollisionable {
		public:
			// Бонус действует до конца уровня (до смерти/рестарта уровня).
			static constexpr int FOREVER = -1;

		private:
			using Clock = std::chrono::steady_clock;

			Clock::time_point immortal_until = Clock::time_point::min();
			Clock::time_point water_walking_until = Clock::time_point::min();
			// Марио сейчас стоит на воде: перк не пропадает под ногами.
			bool on_water = false;

		public:
			Mario(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			// God mode: бессмертие и хождение по воде.
			void grant_immortality(const int duration_ms = FOREVER) noexcept;
			void grant_water_walking(const int duration_ms = FOREVER) noexcept;
			bool is_immortal() const noexcept;
			bool can_walk_on_water() const noexcept;

			// Поставить Марио на поверхность воды (water_top - верхняя строка воды).
			void stand_on_water(const int water_top) noexcept;
			// Бессмертный Марио, упавший за карту, возвращается наверх.
			void return_to_top() noexcept;

			// Бессмертного Марио убить нельзя.
			void kill() noexcept override;
			
			void move_map_left() noexcept;
			void move_map_right() noexcept;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

		private:
			static Clock::time_point deadline(const int duration_ms) noexcept;
	};
}
