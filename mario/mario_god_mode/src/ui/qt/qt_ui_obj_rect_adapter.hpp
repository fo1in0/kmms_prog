#pragma once

#include <QRect>

#include "qt_ui_obj.hpp"
#include "rect.hpp"

namespace reo {
	class QtUIObjectRectAdapter : virtual public Rect, public QtUIObject {
		public:
			QtUIObjectRectAdapter() = default;

			int get_bottom() const noexcept override;
			int get_height() const noexcept override;
			int get_left() const noexcept override;
			int get_right() const noexcept override;
			int get_top() const noexcept override;

		protected:
			// Прямоугольник объекта в пикселях кадра.
			QRect get_pixel_rect() const noexcept;
	};
}
