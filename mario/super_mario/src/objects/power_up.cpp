#include "power_up.hpp"

#include "mario.hpp"

using biv::PowerUp;

PowerUp::PowerUp(
	const Coord& top_left, const int width, const int height,
	const BonusType type
) : RectMapMovableAdapter(top_left, width, height), type(type) {
	vspeed = 0;
	hspeed = 0.2;
}

biv::Rect PowerUp::get_rect() const noexcept {
	return {top_left, width, height};
}

biv::Speed PowerUp::get_speed() const noexcept {
	return {vspeed, hspeed};
}

biv::BonusType PowerUp::get_type() const noexcept {
	return type;
}

void PowerUp::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void PowerUp::process_mario_collision(Collisionable* collisionable) noexcept {
	Mario* mario = dynamic_cast<Mario*>(collisionable);
	if (mario == nullptr) {
		return;
	}

	switch (type) {
		case BonusType::IMMORTALITY:
			mario->grant_immortality(IMMORTALITY_MS);
			break;
		case BonusType::IMMORTALITY_LEVEL:
			mario->grant_immortality(Mario::FOREVER);
			break;
		case BonusType::WATER_WALKING:
			mario->grant_water_walking(WATER_WALKING_MS);
			break;
		default:
			break;
	}
	kill();
}

void PowerUp::process_vertical_static_collision(Rect* obj) noexcept {
	// Как и деньги, бонус может свалиться с корабля.
	// Особенность модели вертикального передвижения в игре.
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}
