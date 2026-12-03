#include "qt_enemy.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtEnemy;

QtEnemy::QtEnemy(const Coord& top_left, const int width, const int height)
	: Enemy(top_left, width, height) {}

reo::QtLayer QtEnemy::get_layer() const noexcept {
	return QtLayer::CHARACTER;
}

void QtEnemy::draw(QPainter& painter) const {
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();

	// Сбитый враг падает вниз вверх ногами.
	sprite_painter::draw_sprite(
		painter,
		is_active() ? storage.get(Sprite::ENEMY) : storage.get_flipped(Sprite::ENEMY),
		get_pixel_rect()
	);
}
