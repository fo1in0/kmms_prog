#pragma once

#include <QRect>

namespace reo {
	struct QtMetrics {
		static constexpr int CELL_WIDTH = 4;
		static constexpr int CELL_HEIGHT = 8;

		static QRect to_pixels(
			const int left, const int top, const int right, const int bottom
		) noexcept {
			return QRect(
				left * CELL_WIDTH,
				top * CELL_HEIGHT,
				(right - left) * CELL_WIDTH,
				(bottom - top) * CELL_HEIGHT
			);
		}
	};
}
