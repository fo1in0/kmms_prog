#include "full_box.hpp"

#include <random>

using biv::FullBox;

FullBox::FullBox(
	const Coord& top_left, 
	const int width, const int height,
	UIFactory* ui_factory,
	const BonusType content
) : Box(top_left, width, height), ui_factory(ui_factory), content(content) {}

biv::Rect FullBox::get_rect() const noexcept {
	return {top_left, width, height};
}

biv::Speed FullBox::get_speed() const noexcept {
	return {0, 0};
}

void FullBox::process_horizontal_static_collision(Rect* obj) noexcept {}

void FullBox::process_mario_collision(Collisionable* mario) noexcept {
	if (mario->get_speed().v < 0) {
		kill();
		
		const BonusType bonus = choose_content();
		const Coord pos = {top_left.x, top_left.y - 3};
		if (bonus == BonusType::MONEY) {
			ui_factory->create_money(pos, 3, 2);
		} else {
			ui_factory->create_power_up(pos, 3, 2, bonus);
		}
	}
}

void FullBox::process_vertical_static_collision(Rect* obj) noexcept {}

biv::BonusType FullBox::choose_content() const {
	if (content != BonusType::RANDOM) {
		return content;
	}

	static std::mt19937 generator{std::random_device{}()};
	std::uniform_int_distribution<int> percent(0, 99);

	if (percent(generator) >= BONUS_CHANCE_PERCENT) {
		return BonusType::MONEY;
	}
	return percent(generator) % 2 == 0 
		? BonusType::IMMORTALITY 
		: BonusType::WATER_WALKING;
}
