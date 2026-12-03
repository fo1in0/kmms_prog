#pragma once

#include "god_mode_power_up.hpp"
#include "qt_ui_obj_rect_adapter.hpp"
#include "water_walking_power_up.hpp"

namespace reo {
	class QtGodModePowerUp : public GodModePowerUp, public QtUIObjectRectAdapter {
		public:
			QtGodModePowerUp(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};

	class QtWaterWalkingPowerUp : public WaterWalkingPowerUp, public QtUIObjectRectAdapter {
		public:
			QtWaterWalkingPowerUp(
				const Coord& top_left, const int width, const int height,
				const int duration_ms
			);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
