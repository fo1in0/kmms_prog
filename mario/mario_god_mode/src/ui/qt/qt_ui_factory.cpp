#include <utility>
#include "qt_ui_factory.hpp"

using reo::QtUIFactory;

QtUIFactory::QtUIFactory(Game* game) : UIFactory(game) {}

void QtUIFactory::clear_data() {
	game->remove_objs();
	game_map->remove_objs();
	delete mario;
	mario = nullptr;
	boxes.clear();
	full_boxes.clear();
	ships.clear();
	enemies.clear();
	flying_enemies.clear();
	jumping_enemies.clear();
	floating_platforms.clear();
	moneys.clear();
	power_ups.clear();
}

void QtUIFactory::create_box(
	const Coord& top_left, const int width, const int height
) {
	QtBox* box = new QtBox(top_left, width, height);
	boxes.push_back(box);
	game->add_map_movable(box);
	game->add_static_obj(box);
	game_map->add_obj(box);
}

void QtUIFactory::create_enemy(
	const Coord& top_left, const int width, const int height
) {
	QtEnemy* enemy = new QtEnemy(top_left, width, height);
	enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game->add_enemy(enemy);
	game_map->add_obj(enemy);
}

void QtUIFactory::create_flying_enemy(
	const Coord& top_left, const int width, const int height
) {
	QtFlyingEnemy* enemy = new QtFlyingEnemy(top_left, width, height);
	flying_enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game->add_flying_enemy(enemy);
	game_map->add_obj(enemy);
}

void QtUIFactory::create_jumping_enemy(
	const Coord& top_left, const int width, const int height
) {
	QtJumpingEnemy* enemy = new QtJumpingEnemy(top_left, width, height);
	jumping_enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game->add_jumping_enemy(enemy);
	game_map->add_obj(enemy);
}

void QtUIFactory::create_floating_platform(
	const Coord& top_left, const int width, const int height
) {
	QtFloatingPlatform* platform =
		new QtFloatingPlatform(top_left, width, height);
	floating_platforms.push_back(platform);
	game->add_map_movable(platform);
	game->add_movable(platform);
	game->add_static_obj(platform);
	game->add_collisionable(platform);
	game->add_floating_platform(platform);
	game->add_moving_collisionable(platform);
	game_map->add_obj(platform);
}

void QtUIFactory::create_full_box(
	const Coord& top_left, const int width, const int height,
	std::unique_ptr<BoxContent> content
) {
	QtFullBox* full_box = new QtFullBox(
		top_left, width, height, this, std::move(content)
	);
	full_boxes.push_back(full_box);
	game->add_collisionable(full_box);
	game->add_full_box(full_box);
	game->add_map_movable(full_box);
	game->add_static_obj(full_box);
	game_map->add_obj(full_box);
}

void QtUIFactory::create_mario(
	const Coord& top_left, const int width, const int height
) {
	game->remove_collisionable(mario);
	game->remove_movable(mario);
	game->remove_moving_collisionable(mario);
	game->remove_mario();
	game_map->remove_obj(mario);

	delete mario;
	mario = nullptr;

	mario = new QtMario(top_left, width, height);

	game->add_collisionable(mario);
	game->add_movable(mario);
	game->add_moving_collisionable(mario);
	game->add_mario(mario);
	game_map->add_obj(mario);
}

void QtUIFactory::create_money(
	const Coord& top_left, const int width, const int height
) {
	QtMoney* money = new QtMoney(top_left, width, height);
	moneys.push_back(money);
	game->add_map_movable(money);
	game->add_movable(money);
	game->add_collisionable(money);
	game->add_money(money);
	game_map->add_obj(money);
}

void QtUIFactory::create_god_mode_power_up(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) {
	QtGodModePowerUp* power_up = new QtGodModePowerUp(
		top_left, width, height, duration_ms
	);
	power_ups.push_back(power_up);
	game->add_map_movable(power_up);
	game->add_movable(power_up);
	game->add_collisionable(power_up);
	game->add_god_mode_power_up(power_up);
	game_map->add_obj(power_up);
}

void QtUIFactory::create_water_walking_power_up(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) {
	QtWaterWalkingPowerUp* power_up = new QtWaterWalkingPowerUp(
		top_left, width, height, duration_ms
	);
	power_ups.push_back(power_up);
	game->add_map_movable(power_up);
	game->add_movable(power_up);
	game->add_collisionable(power_up);
	game->add_water_walking_power_up(power_up);
	game_map->add_obj(power_up);
}

void QtUIFactory::create_ship(
	const Coord& top_left, const int width, const int height
) {
	QtShip* ship = new QtShip(top_left, width, height);
	ships.push_back(ship);
	game->add_map_movable(ship);
	game->add_static_obj(ship);
	game_map->add_obj(ship);
}

reo::GameMap* QtUIFactory::get_game_map(const int height, const int width) {
	if (game_map == nullptr) {
		game_map = new QtGameMap(height, width);
	}

	return game_map;
}

reo::Mario* QtUIFactory::get_mario() {
	return mario;
}
