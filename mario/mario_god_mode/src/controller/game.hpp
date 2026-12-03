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
	class Enemy;
	class FlyingEnemy;
	class FloatingPlatform;
	class FullBox;
	class GodModePowerUp;
	class JumpingEnemy;
	class Money;
	class WaterWalkingPowerUp;

	class Game {
		private:
			std::vector<MapMovable*> map_movable_objs;
			std::vector<Rect*> static_objs;
			std::vector<Collisionable*> collisionable_objs;
			std::vector<Movable*> movable_objs;
			std::vector<MovingCollisionable*> moving_collisionable_objs;
			
			// Объекты, которые по-разному взаимодействуют с Марио,
			// хранятся по видам: для каждого вида своя проверка столкновения.
			std::vector<Collisionable*> enemies_;
			std::vector<JumpingEnemy*> jumping_enemies_;
			std::vector<FlyingEnemy*> flying_enemies_;
			std::vector<Money*> moneys_;
			std::vector<FullBox*> full_boxes_;
			std::vector<FloatingPlatform*> floating_platforms_;
			std::vector<GodModePowerUp*> god_mode_power_ups_;
			std::vector<WaterWalkingPowerUp*> water_walking_power_ups_;

			Mario* mario = nullptr;
			
			bool is_finished_ = false;
			bool is_level_end_ = false;
			int map_height_ = 30;
			int water_top_ = 27;
			
		public:
			Game(const int map_height = 30, const int water_top = 27);

			void add_collisionable(Collisionable*);
			void add_map_movable(MapMovable*);
			void add_mario(Mario*);

			void add_enemy(Enemy*);
			void add_flying_enemy(FlyingEnemy*);
			void add_floating_platform(FloatingPlatform*);
			void add_full_box(FullBox*);
			void add_god_mode_power_up(GodModePowerUp*);
			void add_jumping_enemy(JumpingEnemy*);
			void add_money(Money*);
			void add_water_walking_power_up(WaterWalkingPowerUp*);
			void add_movable(Movable*);
			void add_moving_collisionable(MovingCollisionable*);
			void add_static_obj(Rect*);
			
			void check_horizontally_static_collisions() noexcept;

			// Столкновения Марио: отдельная проверка для каждого вида объектов.
			void check_mario_collision();
			void check_mario_enemy_collision();
			void check_mario_flying_enemy_collision();
			void check_mario_floating_platform_collision();
			void check_mario_full_box_collision();
			void check_mario_god_mode_power_up_collision();
			void check_mario_jumping_enemy_collision();
			void check_mario_money_collision();
			void check_mario_water_walking_power_up_collision();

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