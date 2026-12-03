#include "qt_full_box.hpp"

#include <utility>

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtFullBox;

QtFullBox::QtFullBox(
	const Coord& top_left,
	const int width, const int height,
	UIFactory* ui_factory,
	std::unique_ptr<BoxContent> content
) : FullBox(top_left, width, height, ui_factory, std::move(content)) {}

reo::QtLayer QtFullBox::get_layer() const noexcept {
	return QtLayer::TERRAIN;
}

void QtFullBox::draw(QPainter& painter) const {
	// Блок с "?" после удара становится пустым.
	sprite_painter::draw_tiled(
		painter,
		QtSpriteStorage::get_instance().get(
			is_active_ ? Sprite::BLOCK_QUESTION : Sprite::BLOCK_EMPTY
		),
		get_pixel_rect()
	);
}
