#include "qt_box.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtBox;

QtBox::QtBox(const Coord& top_left, const int width, const int height)
	: Box(top_left, width, height) {}

reo::QtLayer QtBox::get_layer() const noexcept {
	return QtLayer::TERRAIN;
}

void QtBox::draw(QPainter& painter) const {
	// Блок имеет фиксированный размер спрайта: широкий объект - это ряд блоков.
	sprite_painter::draw_tiled(
		painter, QtSpriteStorage::get_instance().get(Sprite::BLOCK_BRICK), get_pixel_rect()
	);
}
