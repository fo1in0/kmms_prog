#pragma once

#include <memory>

#include "full_box.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace reo {
	class QtFullBox : public FullBox, public QtUIObjectRectAdapter {
		public:
			QtFullBox(
				const Coord& top_left,
				const int width, const int height,
				UIFactory* ui_factory,
				std::unique_ptr<BoxContent> content
			);

			QtLayer get_layer() const noexcept override;
			void draw(QPainter&) const override;
	};
}
