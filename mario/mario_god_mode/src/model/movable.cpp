#include "movable.hpp"

using reo::Movable;

Movable::Movable(
	const Coord& top_left, 
	const int width, const int height, 
	const float vspeed, const float hspeed
) {
	this->top_left = top_left;
	this->width = width;
	this->height = height;
	this->vspeed = vspeed;
	this->hspeed = hspeed;
}

float Movable::get_vspeed() const noexcept {
	return vspeed;
}

float Movable::get_hspeed() const noexcept {
    return hspeed;
}

void Movable::jump() noexcept {
	if (vspeed == 0) {
		vspeed = JUMP_SPEED;
	}
}

void Movable::move_horizontal_offset(const float offset) noexcept {
	top_left.x += offset;
}

void Movable::move_vertical_offset(const float offset) noexcept {
	top_left.y += offset;
}

void Movable::set_gravity_enabled(const bool enabled) noexcept {
	gravity_enabled_ = enabled;
	if (!gravity_enabled_) {
		vspeed = 0;
	}
}

bool Movable::is_gravity_enabled() const noexcept {
	return gravity_enabled_;
}

// ----------------------------------------------------------------------------
// 									VIRTUAL
// ----------------------------------------------------------------------------
void Movable::move_horizontally() noexcept {
	top_left.x += hspeed;
}

void Movable::move_vertically() noexcept {
	if (!gravity_enabled_) {
		return;
	}

	if (vspeed < MAX_V_SPEED) {
		vspeed += V_ACCELERATION;
	}
	top_left.y += vspeed;
}
