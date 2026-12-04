#include "full_box.hpp"

#include <utility>

using reo::FullBox;

FullBox::FullBox(
	const Coord& top_left,
	const int width, const int height,
	UIFactory* ui_factory,
	std::unique_ptr<BoxContent> content
) : Box(top_left, width, height),
	ui_factory(ui_factory),
	content_(std::move(content)) {}

reo::Rect FullBox::get_rect() const noexcept {
	return {top_left, width, height};
}

reo::Speed FullBox::get_speed() const noexcept {
	return {0, 0};
}

void FullBox::process_horizontal_static_collision(Rect*) noexcept {}

void FullBox::hit_from_below() noexcept {
	if (!is_active() || !content_) {
		return;
	}

	kill();
	const Coord position = {top_left.x, top_left.y - 3};
	content_->spawn(*ui_factory, position);
}

void FullBox::process_vertical_static_collision(Rect*) noexcept {}

void FullBox::process_collision(Collisionable* other) noexcept {
	// Ящик открывается, только если его ударили снизу (другой объект движется вверх).
	if (other->get_speed().v < 0) {
		hit_from_below();
	}
}
