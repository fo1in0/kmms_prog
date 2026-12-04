#pragma once

#include "power_up.hpp"

namespace reo {
	// Бонус, активирующий GodMode на заданное время.
	// Подбор бонуса Марио обрабатывается через абстракцию Collisionable.
	class GodModePowerUp : public PowerUp {
		public:
			static constexpr int DEFAULT_DURATION_MS = 15000;
			static constexpr int FOREVER = -1;

			GodModePowerUp(
				const Coord& top_left, const int width, const int height,
				const int duration_ms = DEFAULT_DURATION_MS
			);


			std::unique_ptr<Perk> create_perk() const override;

		private:
			int duration_ms_;
	};
}
