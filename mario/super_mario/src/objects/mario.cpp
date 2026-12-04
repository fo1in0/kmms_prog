#include "mario.hpp"

#include "map_movable.hpp"

using biv::Mario;

Mario::Mario(const Coord& top_left, const int width, const int height) 
	: MovingCollisionable(top_left, width, height, 0, 0) {}

biv::Rect Mario::get_rect() const noexcept {
	return {top_left, width, height};
}

biv::Speed Mario::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Mario::grant_immortality(const int duration_ms) noexcept {
	immortal_until = deadline(duration_ms);
}

void Mario::grant_water_walking(const int duration_ms) noexcept {
	water_walking_until = deadline(duration_ms);
}

bool Mario::is_immortal() const noexcept {
	return Clock::now() < immortal_until;
}

bool Mario::can_walk_on_water() const noexcept {
	// Если перк закончился, пока Марио стоит на воде, он не тонет:
	// перк пропадает, как только Марио оторвётся от воды (прыжок).
	return on_water || Clock::now() < water_walking_until;
}

void Mario::stand_on_water(const int water_top) noexcept {
	if (top_left.y + height > water_top) {
		top_left.y = water_top - height;
		vspeed = 0;
		on_water = true;
	} else {
		on_water = false;
	}
}

void Mario::return_to_top() noexcept {
	top_left.y = 0;
	vspeed = 0;
}

void Mario::kill() noexcept {
	if (!is_immortal()) {
		Collisionable::kill();
	}
}

void Mario::move_map_left() noexcept {
	move_horizontal_offset(biv::MapMovable::MAP_STEP);
}

void Mario::move_map_right() noexcept {
	move_horizontal_offset(-biv::MapMovable::MAP_STEP);
}

void Mario::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void Mario::process_mario_collision(Collisionable* mario) noexcept {}

void Mario::process_vertical_static_collision(Rect* obj) noexcept {
	if (vspeed > 0) {
		top_left.y -= vspeed;
	} else if (vspeed < 0) {
		top_left.y -= vspeed;
	}
	vspeed = 0;
}

Mario::Clock::time_point Mario::deadline(const int duration_ms) noexcept {
	if (duration_ms < 0) {
		return Clock::time_point::max();
	}
	return Clock::now() + std::chrono::milliseconds(duration_ms);
}
