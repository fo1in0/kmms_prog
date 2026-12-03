#pragma once

#include <QPainter>

namespace reo {
	enum class QtLayer {
		TERRAIN,
		ITEM,
		CHARACTER
	};

	class QtUIObject {
		public:
			virtual ~QtUIObject() = default;

			virtual int get_bottom() const noexcept = 0;
			virtual int get_height() const noexcept = 0;
			virtual int get_left() const noexcept = 0;
			virtual int get_right() const noexcept = 0;
			virtual int get_top() const noexcept = 0;

			virtual QtLayer get_layer() const noexcept = 0;
			virtual void draw(QPainter&) const = 0;
	};
}
