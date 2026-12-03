#include "qt_flying_enemy.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtFlyingEnemy;

QtFlyingEnemy::QtFlyingEnemy(const Coord& top_left, const int width, const int height)
	: FlyingEnemy(top_left, width, height) {}

reo::QtLayer QtFlyingEnemy::get_layer() const noexcept {
	return QtLayer::CHARACTER;
}

void QtFlyingEnemy::draw(QPainter& painter) const {
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();

	// Сбитый враг падает вниз вверх ногами.
	sprite_painter::draw_sprite(
		painter,
		is_active() ? storage.get(Sprite::FLYING_ENEMY) : storage.get_flipped(Sprite::FLYING_ENEMY),
		get_pixel_rect()
	);
}
