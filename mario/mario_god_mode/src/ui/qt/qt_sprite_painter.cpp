#include "qt_sprite_painter.hpp"

#include <algorithm>

namespace reo {
	namespace sprite_painter {
		void draw_sprite(
			QPainter& painter, const QImage& sprite, const QRect& area
		) {
			const int x = area.left() + (area.width() - sprite.width()) / 2;
			const int y = area.bottom() + 1 - sprite.height();
			painter.drawImage(x, y, sprite);
		}

		void draw_tiled(
			QPainter& painter, const QImage& tile, const QRect& area
		) {
			if (tile.isNull() || area.isEmpty()) {
				return;
			}

			for (int y = area.top(); y <= area.bottom(); y += tile.height()) {
				const int h = std::min(tile.height(), area.bottom() + 1 - y);

				for (int x = area.left(); x <= area.right(); x += tile.width()) {
					const int w = std::min(tile.width(), area.right() + 1 - x);
					painter.drawImage(x, y, tile, 0, 0, w, h);
				}
			}
		}
	}
}
