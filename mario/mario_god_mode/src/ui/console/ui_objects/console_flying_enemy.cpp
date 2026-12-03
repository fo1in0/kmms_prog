#include "console_flying_enemy.hpp"

using reo::ConsoleFlyingEnemy;

ConsoleFlyingEnemy::ConsoleFlyingEnemy(
	const Coord& top_left,
	const int width,
	const int height
)
	: FlyingEnemy(top_left, width, height) {}

char ConsoleFlyingEnemy::get_brush() const noexcept {
	return 'f';
}