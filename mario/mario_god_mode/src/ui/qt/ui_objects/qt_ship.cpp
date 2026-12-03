#include "qt_ship.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtShip;

QtShip::QtShip(const Coord& top_left, const int width, const int height)
	: Ship(top_left, width, height) {}

reo::QtLayer QtShip::get_layer() const noexcept {
	return QtLayer::TERRAIN;
}

void QtShip::draw(QPainter& painter) const {
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();
	const QRect area = get_pixel_rect();

	// Верхний ряд - трава, ниже - земля. Плитки повторяются, а не растягиваются.
	const QImage& top = storage.get(Sprite::GROUND_TOP);
	sprite_painter::draw_tiled(
		painter, top, QRect(area.left(), area.top(), area.width(), top.height())
	);
	sprite_painter::draw_tiled(
		painter,
		storage.get(Sprite::GROUND_FILL),
		QRect(
			area.left(), area.top() + top.height(),
			area.width(), area.height() - top.height()
		)
	);
}
