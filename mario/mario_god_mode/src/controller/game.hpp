/**
	- Как объекты раскладываются по контейнерам?
*/

#pragma once

#include <vector>

#include "collisionable.hpp"
#include "moving_collisionable.hpp"
#include "map_movable.hpp"
#include "mario.hpp"
#include "movable.hpp"
#include "rect.hpp"

namespace reo {
	class Game {
		private:
			std::vector<MapMovable*> map_movable_objs;
			std::vector<Rect*> static_objs;
			std::vector<Collisionable*> collisionable_objs;
			std::vector<Collisionable*> enemy_objs;
			std::vector<Collisionable*> money_objs;
			std::vector<Collisionable*> shield_objs;
			std::vector<Collisionable*> water_shield_objs;
			std::vector<Collisionable*> full_box_objs;
			std::vector<Movable*> movable_objs;
			std::vector<MovingCollisionable*> moving_collisionable_objs;
			
			Mario* mario = nullptr;
			
			bool is_finished_ = false;
			bool is_level_end_ = false;
			int map_height_ = 30;
			int water_top_ = 27;
			
		public:
			Game(const int map_height = 30, const int water_top = 27);

			void add_collisionable(Collisionable*);
			void add_enemy(Collisionable*);
			void add_money(Collisionable*);
			void add_shield(Collisionable*);
			void add_water_shield(Collisionable*);
			void add_full_box(Collisionable*);
			void add_map_movable(MapMovable*);
			void add_mario(Mario*);

			void add_movable(Movable*);
			void add_moving_collisionable(MovingCollisionable*);
			void add_static_obj(Rect*);
			
			void check_horizontally_static_collisions() noexcept;

			// Столкновения Марио: отдельная функция на каждый вид объектов.
			// Game работает только с абстракцией Collisionable.
			void check_mario_enemy_collision();
			void check_mario_money_collision();
			void check_mario_shield_collision();
			void check_mario_water_shield_collision();
			void check_mario_full_box_collision();

			// Бессмертный Марио, упавший под карту, возвращается наверх.
			void return_immortal_mario_to_top() noexcept;

			bool check_static_collisions(Collisionable* obj) const noexcept;
			void check_vertically_static_collisions() noexcept;
			
			void finish() noexcept;
			
			bool is_finished() const noexcept;
			bool is_level_end() const noexcept;
			
			void move_map_left() noexcept;
			void move_map_right() noexcept;
			void move_objs_horizontally() noexcept;
			void move_objs_vertically() noexcept;
			
			void remove_collisionable(Collisionable*);
			void remove_map_movable(MapMovable*);
			void remove_mario() noexcept;
			void remove_movable(Movable*);
			void remove_moving_collisionable(MovingCollisionable*);
			void remove_objs();
			void remove_static_obj(Rect*);
			
			void start_level() noexcept;

		private:
			template<class T>
			void remove_obj(std::vector<T*>& container, T* obj);
	};
}