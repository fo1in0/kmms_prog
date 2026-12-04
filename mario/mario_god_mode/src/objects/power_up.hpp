#pragma once

#include "collisionable.hpp"
#include "movable.hpp"
#include "rect.hpp"
#include "rect_map_movable_adapter.hpp"
#include "speed.hpp"
#include "perk.hpp"

#include <memory>

namespace reo {
	// Общая механика подбираемого бонуса. create_perk() создаёт его эффект,
	// Марио получает перк через абстракцию Collisionable, не зная вида бонуса.
	class PowerUp : public RectMapMovableAdapter, public Movable, public Collisionable {
		public:
			PowerUp(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

			// Создаёт перк, который Марио получает при подборе бонуса.
			void process_mario_collision(Collisionable*) noexcept override;

			std::unique_ptr<Perk> create_perk() const override = 0;
	};
}
