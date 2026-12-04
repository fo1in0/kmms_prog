#pragma once

#include "console_ui_obj_rect_adapter.hpp"
#include "power_up.hpp"

namespace biv {
	class ConsolePowerUp : public PowerUp, public ConsoleUIObjectRectAdapter {
		public:
			ConsolePowerUp(
				const Coord& top_left, const int width, const int height,
				const BonusType type
			);

			char get_brush() const noexcept override;
	};
}
