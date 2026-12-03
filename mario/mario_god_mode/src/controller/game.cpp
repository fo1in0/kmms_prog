#include "game.hpp"

#include <algorithm>

#include "enemy.hpp"
#include "floating_platform.hpp"
#include "flying_enemy.hpp"
#include "full_box.hpp"
#include "god_mode_power_up.hpp"
#include "jumping_enemy.hpp"
#include "money.hpp"
#include "water_walking_power_up.hpp"

using reo::Game;

Game::Game(const int map_height, const int water_top)
	: map_height_(map_height), water_top_(water_top) {}

void Game::add_collisionable(Collisionable* obj) {
	collisionable_objs.push_back(obj);
}

void Game::add_map_movable(MapMovable* obj) {
	map_movable_objs.push_back(obj);
}

void Game::add_mario(Mario* obj) {
	mario = obj;
	if (mario != nullptr) {
		mario->set_water_top(water_top_);
	}
}

void Game::add_enemy(Enemy* obj) {
	enemies_.push_back(obj);
}

void Game::add_flying_enemy(FlyingEnemy* obj) {
	flying_enemies_.push_back(obj);
}

void Game::add_floating_platform(FloatingPlatform* obj) {
	floating_platforms_.push_back(obj);
}

void Game::add_full_box(FullBox* obj) {
	full_boxes_.push_back(obj);
}

void Game::add_god_mode_power_up(GodModePowerUp* obj) {
	god_mode_power_ups_.push_back(obj);
}

void Game::add_jumping_enemy(JumpingEnemy* obj) {
	jumping_enemies_.push_back(obj);
}

void Game::add_money(Money* obj) {
	moneys_.push_back(obj);
}

void Game::add_water_walking_power_up(WaterWalkingPowerUp* obj) {
	water_walking_power_ups_.push_back(obj);
}

void Game::add_movable(Movable* obj) {
	movable_objs.push_back(obj);
}

void Game::add_moving_collisionable(MovingCollisionable* obj) {
	moving_collisionable_objs.push_back(obj);
}

void Game::add_static_obj(Rect* obj) {
	static_objs.push_back(obj);
}

void Game::check_horizontally_static_collisions() noexcept {
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				obj->process_horizontal_static_collision(static_obj);
				break;
			}
		}
	}
}

void Game::check_mario_collision() {
	check_mario_full_box_collision();
	check_mario_floating_platform_collision();
	check_mario_enemy_collision();
	check_mario_jumping_enemy_collision();
	check_mario_flying_enemy_collision();
	check_mario_money_collision();
	check_mario_god_mode_power_up_collision();
	check_mario_water_walking_power_up_collision();

	return_immortal_mario_to_top();
}

void Game::check_mario_enemy_collision() {
	for (int i = 0; i < enemies_.size(); i++) {
		Collisionable* obj = enemies_[i];
		if (obj->has_collision(mario)) {
			mario->process_enemy_collision(obj);
			obj->process_mario_collision(mario);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				enemies_[i] = enemies_.back();
				enemies_.pop_back();
				i--;
			}
		}
	}
}

// Не надо
void Game::check_mario_flying_enemy_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(flying_enemies_.size()); i++) {
		FlyingEnemy* obj = flying_enemies_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				flying_enemies_[i] = flying_enemies_.back();
				flying_enemies_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_floating_platform_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(floating_platforms_.size()); i++) {
		FloatingPlatform* obj = floating_platforms_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				floating_platforms_[i] = floating_platforms_.back();
				floating_platforms_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_full_box_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(full_boxes_.size()); i++) {
		FullBox* obj = full_boxes_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				full_boxes_[i] = full_boxes_.back();
				full_boxes_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_god_mode_power_up_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(god_mode_power_ups_.size()); i++) {
		GodModePowerUp* obj = god_mode_power_ups_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				god_mode_power_ups_[i] = god_mode_power_ups_.back();
				god_mode_power_ups_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_jumping_enemy_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(jumping_enemies_.size()); i++) {
		JumpingEnemy* obj = jumping_enemies_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				jumping_enemies_[i] = jumping_enemies_.back();
				jumping_enemies_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_money_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(moneys_.size()); i++) {
		Money* obj = moneys_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				moneys_[i] = moneys_.back();
				moneys_.pop_back();
				i--;
			}
		}
	}
}

void Game::check_mario_water_walking_power_up_collision() {
	if (mario == nullptr) {
		return;
	}

	for (int i = 0; i < static_cast<int>(water_walking_power_ups_.size()); i++) {
		WaterWalkingPowerUp* obj = water_walking_power_ups_[i];
		if (obj->has_collision(mario)) {
			mario->process_collision(*obj);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				remove_obj<Collisionable>(collisionable_objs, obj);
				water_walking_power_ups_[i] = water_walking_power_ups_.back();
				water_walking_power_ups_.pop_back();
				i--;
			}
		}
	}
}

void Game::return_immortal_mario_to_top() noexcept {
	// GodMode сообщает модели о защите от смерти через Perk::prevents_death().
	// Возврат на карту выполняет сам Mario через публичную операцию модели.
	if (
		mario != nullptr && mario->is_active() &&
		mario->is_immortal() && mario->get_top() > map_height_
	) {
		mario->return_to_top();
	}
}

bool Game::check_static_collisions(Collisionable* obj) const noexcept {
	for (Rect* static_obj: static_objs) {
		if (obj->has_collision(static_obj)) {
			return true;
		}
	}
	return false;
}

void Game::check_vertically_static_collisions() noexcept {
	if (mario->has_collision(static_objs[static_objs.size() - 1])) {
		is_level_end_ = true;
	}
	
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				obj->process_vertical_static_collision(static_obj);
				break;
			}
		}
	}

}

void Game::finish() noexcept {
	is_finished_ = true;
}

bool Game::is_finished() const noexcept {
	return is_finished_;
}

bool Game::is_level_end() const noexcept {
	return is_level_end_;
}

void Game::move_map_left() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_left();
	}
}

void Game::move_map_right() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_right();
	}
}

void Game::move_objs_horizontally() noexcept {
    for (Movable* obj : movable_objs) {
        obj->move_horizontally();
    }

    for (MovingCollisionable* obj : moving_collisionable_objs) {
        if (obj == mario) {
            continue;
        }

        if (
            mario->get_bottom() == obj->get_top() &&
            mario->get_right() > obj->get_left() &&
            mario->get_left() < obj->get_right()
        ) {
            mario->move_horizontal_offset(obj->get_hspeed());
        }
    }
}

void Game::move_objs_vertically() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_vertically();
	}
}

void Game::remove_collisionable(Collisionable* obj) {
	remove_obj(collisionable_objs, obj);
}

void Game::remove_map_movable(MapMovable* obj) {
	remove_obj(map_movable_objs, obj);
}

void Game::remove_mario() noexcept {
	mario = nullptr;
}

void Game::remove_movable(Movable* obj) {
	remove_obj(movable_objs, obj);
}

void Game::remove_moving_collisionable(MovingCollisionable* obj) {
	remove_obj(moving_collisionable_objs, obj);
}

void Game::remove_objs() {
	collisionable_objs.clear();
	enemies_.clear();
	jumping_enemies_.clear();
	flying_enemies_.clear();
	moneys_.clear();
	full_boxes_.clear();
	floating_platforms_.clear();
	god_mode_power_ups_.clear();
	water_walking_power_ups_.clear();
	map_movable_objs.clear();
	movable_objs.clear();
	moving_collisionable_objs.clear();
	static_objs.clear();
	remove_mario();
}

void Game::remove_static_obj(Rect* obj) {
	remove_obj(static_objs, obj);
}

void Game::start_level() noexcept {
	is_level_end_ = false;
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
template<class T>
void Game::remove_obj(std::vector<T*>& container, T* obj) {
	container.erase(
		std::remove(
			container.begin(), container.end(), obj
		), 
		container.end()
	);
}