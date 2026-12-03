#include "qt_floating_platform.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtFloatingPlatform;

QtFloatingPlatform::QtFloatingPlatform(
	const Coord& top_left,
	const int width,
	const int height
) : FloatingPlatform(top_left, width, height) {}

reo::QtLayer QtFloatingPlatform::get_layer() const noexcept {
	return QtLayer::TERRAIN;
}

void QtFloatingPlatform::draw(QPainter& painter) const {
	sprite_painter::draw_tiled(
		painter, QtSpriteStorage::get_instance().get(Sprite::PLATFORM), get_pixel_rect()
	);
}
