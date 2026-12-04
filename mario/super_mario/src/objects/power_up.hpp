#pragma once

#include "bonus_type.hpp"
#include "collisionable.hpp"
#include "movable.hpp"
#include "rect.hpp"
#include "rect_map_movable_adapter.hpp"
#include "speed.hpp"

namespace biv {
	// Бонус-предмет (звезда / хождение по воде), который выпадает из ящика.
	// Ведёт себя как Money: скользит, отскакивает, падает. Марио подбирает
	// его, просто коснувшись. Создаётся только на 3 уровне.
	class PowerUp : public RectMapMovableAdapter, public Movable, public Collisionable {
		public:
			// Сколько действуют бонусы, выпавшие из ящиков (мс).
			static constexpr int IMMORTALITY_MS = 15000;
			static constexpr int WATER_WALKING_MS = 20000;

		protected:
			BonusType type;

		public:
			PowerUp(
				const Coord& top_left, const int width, const int height,
				const BonusType type
			);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;
			BonusType get_type() const noexcept;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
	};
}
