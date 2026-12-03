#pragma once

#include <QImage>
#include <QPainter>
#include <QRect>

namespace reo {
	namespace sprite_painter {
		void draw_sprite(QPainter&, const QImage& sprite, const QRect& area);

		void draw_tiled(QPainter&, const QImage& tile, const QRect& area);
	}
}
