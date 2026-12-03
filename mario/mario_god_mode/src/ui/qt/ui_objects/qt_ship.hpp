#pragma once

#include "qt_ui_obj_rect_adapter.hpp"
#include "ship.hpp"

namespace reo {
	class QtShip : public Ship, public QtUIObjectRectAdapter {
		public:
			QtShip(const Coord& top_left, const int width, const int height);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
