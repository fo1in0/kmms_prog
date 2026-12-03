#pragma once

#include "floating_platform.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace reo {
	class QtFloatingPlatform :
		public FloatingPlatform,
		public QtUIObjectRectAdapter {
		public:
			QtFloatingPlatform(
				const Coord& top_left,
				const int width,
				const int height
			);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
