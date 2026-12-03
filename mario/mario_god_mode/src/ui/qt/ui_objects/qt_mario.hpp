#pragma once

#include "mario.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace reo {
	class QtMario : public Mario, public QtUIObjectRectAdapter {
		public:
			QtMario(const Coord& top_left, const int width, const int height);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
