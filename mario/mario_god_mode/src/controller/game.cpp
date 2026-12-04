#include "game.hpp"

#include <algorithm>


using reo::Game;

Game::Game(const int map_height, const int water_top)
	: map_height_(map_height), water_top_(water_top) {}

void Game::add_collisionable(Collisionable* obj) {
	collisionable_objs.push_back(obj);
}

void Game::add_enemy(Collisionable* obj) {
	enemy_objs.push_back(obj);
}

void Game::add_money(Collisionable* obj){
	money_objs.push_back(obj);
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

void Game::check_mario_enemy_collision() {
	for (int i = 0; i < static_cast<int>(enemy_objs.size()); i++) {
		if (mario == nullptr || !mario->is_active()) {
			return;
		}

		Collisionable* enemy = enemy_objs[i];
		if (!enemy->has_collision(mario)) {
			continue;
		}

		mario->process_collision(enemy);
		enemy->process_collision(mario);

		if (!enemy->is_active()) {
			enemy_objs.erase(enemy_objs.begin() + i);
			i--;
			remove_collisionable(enemy);
		}
	}
}

void Game::check_mario_money_collision() {
	for (int i = 0; i < static_cast<int>(money_objs.size()); i++) {
		if (mario == nullptr || !mario->is_active()) {
			return;
		}

		Collisionable* money = money_objs[i];
		if (!money->has_collision(mario)) {
			continue;
		}

		money->process_collision(mario);

		if (!money->is_active()) {
			money_objs.erase(money_objs.begin() + i);
			i--;
			remove_collisionable(money);
		}
	}
}


// check_mario_shield_collision(), check_mario_water_shield_collision().
void Game::check_mario_collision() {
	for (int i = 0; i < static_cast<int>(collisionable_objs.size()); i++) {
		if (mario == nullptr || !mario->is_active()) {
			break;
		}

		Collisionable* obj = collisionable_objs[i];
		bool is_enemy = std::find(
			enemy_objs.begin(), enemy_objs.end(), obj
		) != enemy_objs.end();
		bool is_money = std::find(
			money_objs.begin(), money_objs.end(), obj
		) != money_objs.end();
		if (obj == mario || is_enemy || is_money ||!obj->has_collision(mario)) {
			continue;
		}

		mario->process_collision(obj);
		obj->process_collision(mario);

		if (!obj->is_active()) {
			collisionable_objs.erase(collisionable_objs.begin() + i);
			i--;
		}
	}

	return_immortal_mario_to_top();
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
	enemy_objs.clear();
	money_objs.clear();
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