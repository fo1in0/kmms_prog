#include "power_up.hpp"


using reo::PowerUp;

PowerUp::PowerUp(
	const Coord& top_left, const int width, const int height
) : RectMapMovableAdapter(top_left, width, height) {
	vspeed = 0;
	hspeed = 0.2;
}

reo::Rect PowerUp::get_rect() const noexcept {
	return {top_left, width, height};
}

reo::Speed PowerUp::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void PowerUp::process_horizontal_static_collision(Rect*) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void PowerUp::process_vertical_static_collision(Rect*) noexcept {
	// Как и деньги, бонус может свалиться с корабля.
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}

void PowerUp::process_mario_collision(Collisionable*) noexcept {
	// Бонус подобран: объект сам выходит из игры.
	kill();
}
