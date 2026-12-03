#include "qt_jumping_enemy.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtJumpingEnemy;

QtJumpingEnemy::QtJumpingEnemy(const Coord& top_left, const int width, const int height)
	: JumpingEnemy(top_left, width, height) {}

reo::QtLayer QtJumpingEnemy::get_layer() const noexcept {
	return QtLayer::CHARACTER;
}

void QtJumpingEnemy::draw(QPainter& painter) const {
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();

	// Сбитый враг падает вниз вверх ногами.
	sprite_painter::draw_sprite(
		painter,
		is_active() ? storage.get(Sprite::JUMPING_ENEMY) : storage.get_flipped(Sprite::JUMPING_ENEMY),
		get_pixel_rect()
	);
}
