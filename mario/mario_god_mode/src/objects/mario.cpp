#include "mario.hpp"

#include "map_movable.hpp"

#include "enemy.hpp"
#include "floating_platform.hpp"
#include "flying_enemy.hpp"
#include "full_box.hpp"
#include "god_mode_power_up.hpp"
#include "jumping_enemy.hpp"
#include "money.hpp"
#include "water_walking_power_up.hpp"

#include <utility>

using reo::Mario;

Mario::Mario(const Coord& top_left, const int width, const int height) 
	: MovingCollisionable(top_left, width, height, 0, 0) {}

reo::Rect Mario::get_rect() const noexcept {
	return {top_left, width, height};
}

reo::Speed Mario::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Mario::add_perk(std::unique_ptr<Perk> perk) {
	if (perk != nullptr) {
		perks_.push_back(std::move(perk));
	}
}

bool Mario::is_immortal() const noexcept {
	for (const std::unique_ptr<Perk>& perk : perks_) {
		if (perk->prevents_death()) {
			return true;
		}
	}
	return false;
}

bool Mario::can_walk_on_water() const noexcept {
	for (const std::unique_ptr<Perk>& perk : perks_) {
		if (perk->disables_gravity()) {
			return true;
		}
	}
	return false;
}

void Mario::set_water_top(const int water_top) noexcept {
	water_top_ = water_top;
}

void Mario::jump() noexcept {
	for (const std::unique_ptr<Perk>& perk : perks_) {
		perk->on_jump();
	}
	set_gravity_enabled(true);
	Movable::jump();
}

void Mario::move_vertically() noexcept {
	if (water_top_ >= 0 && vspeed >= 0 && can_walk_on_water()) {
		const float next_vspeed = vspeed < MAX_V_SPEED
			? vspeed + V_ACCELERATION
			: vspeed;
		const float next_bottom = top_left.y + height + next_vspeed;

		if (next_bottom >= water_top_) {
			top_left.y = water_top_ - height;
			set_gravity_enabled(false);
			for (const std::unique_ptr<Perk>& perk : perks_) {
				perk->on_water_contact();
			}
			return;
		}
	}

	set_gravity_enabled(true);
	Movable::move_vertically();
}

void Mario::return_to_top() noexcept {
	top_left.y = 0;
	vspeed = 0;
}

bool Mario::is_stomping_enemy() const noexcept {
	return vspeed > 0 && vspeed != V_ACCELERATION;
}

void Mario::kill() noexcept {
	if (is_immortal()) {
		return;
	}
	Collisionable::kill();
}

void Mario::turn_left() noexcept {
	is_facing_right_ = false;
}

void Mario::turn_right() noexcept {
	is_facing_right_ = true;
}

bool Mario::is_facing_right() const noexcept {
	return is_facing_right_;
}

void Mario::move_map_left() noexcept {
	move_horizontal_offset(reo::MapMovable::MAP_STEP);
}

void Mario::move_map_right() noexcept {
	move_horizontal_offset(-reo::MapMovable::MAP_STEP);
}

void Mario::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void Mario::process_vertical_static_collision(Rect* obj) noexcept {
	if (obj == nullptr) {
		return;
	}

	if (vspeed > 0) {
		top_left.y = obj->get_top() - height;
		vspeed = 0;
	} else if (vspeed < 0) {
		top_left.y = obj->get_bottom();
		vspeed = 0;
	}
}

void Mario::fight_enemy(Collisionable& enemy) noexcept {
	if (is_stomping_enemy()) {
		enemy.kill();
	} else {
		kill();
	}
}

void Mario::process_enemy_collision(Collisionable*) noexcept {
	if (!is_stomping_enemy()) {
		kill();
	}
}

void Mario::process_collision(JumpingEnemy& enemy) noexcept {
	fight_enemy(enemy);
}

void Mario::process_collision(FlyingEnemy& enemy) noexcept {
	fight_enemy(enemy);
}

void Mario::process_collision(Money& money) noexcept {
	money.kill();
}

void Mario::process_collision(FullBox& box) noexcept {
	if (get_vspeed() < 0) {
		box.hit_from_below();
	}
}

void Mario::process_collision(FloatingPlatform&) noexcept {
	// Контакт с платформой обрабатывается в process_vertical_static_collision().
}

void Mario::process_collision(GodModePowerUp& power_up) noexcept {
	if (!power_up.is_active()) {
		return;
	}
	add_perk(power_up.create_perk());
	power_up.kill();
}

void Mario::process_collision(WaterWalkingPowerUp& power_up) noexcept {
	if (!power_up.is_active()) {
		return;
	}
	add_perk(power_up.create_perk());
	power_up.kill();
}
