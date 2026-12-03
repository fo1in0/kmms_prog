#pragma once

#include "enemy.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace reo {
	class QtEnemy : public Enemy, public QtUIObjectRectAdapter {
		public:
			QtEnemy(const Coord& top_left, const int width, const int height);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
