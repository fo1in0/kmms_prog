#pragma once

#include "money.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace reo {
	class QtMoney : public Money, public QtUIObjectRectAdapter {
		public:
			QtMoney(const Coord& top_left, const int width, const int height);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
