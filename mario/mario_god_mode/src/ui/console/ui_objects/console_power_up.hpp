#pragma once

#include "console_ui_obj_rect_adapter.hpp"
#include "god_mode_power_up.hpp"
#include "water_walking_power_up.hpp"

namespace reo {
	class ConsoleGodModePowerUp : public GodModePowerUp, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleGodModePowerUp(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			);

			char get_brush() const noexcept override;
	};

	class ConsoleWaterWalkingPowerUp : public WaterWalkingPowerUp, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleWaterWalkingPowerUp(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			);

			char get_brush() const noexcept override;
	};
}
