#include "qt_money.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtMoney;

QtMoney::QtMoney(const Coord& top_left, const int width, const int height)
	: Money(top_left, width, height) {}

reo::QtLayer QtMoney::get_layer() const noexcept {
	return QtLayer::ITEM;
}

void QtMoney::draw(QPainter& painter) const {
	// Подобранная монета исчезает.
	if (!is_active()) {
		return;
	}

	sprite_painter::draw_sprite(
		painter, QtSpriteStorage::get_instance().get(Sprite::MONEY), get_pixel_rect()
	);
}
