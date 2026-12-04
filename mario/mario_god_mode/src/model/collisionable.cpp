#include "collisionable.hpp"

using reo::Collisionable;

bool Collisionable::has_collision(Rect* obj) const noexcept {
	Rect myself = get_rect();
	return (
		myself.get_right() > obj->get_left() &&
		myself.get_left() < obj->get_right() && 
		myself.get_bottom() > obj->get_top() && 
		myself.get_top() < obj->get_bottom()
	);
}

bool Collisionable::is_active() const noexcept {
	return is_active_;
}

void Collisionable::kill() noexcept {
	is_active_ = false;
}

void Collisionable::process_collision(Collisionable*) noexcept {}

bool Collisionable::is_dangerous() const noexcept {
	return false;
}

bool Collisionable::is_falling() const noexcept {
	return false;
}

bool Collisionable::is_falling_onto(const Collisionable* other) const noexcept {
	if (other == nullptr || !is_falling()) {
		return false;
	}

	const Rect me = get_rect();
	const Rect them = other->get_rect();
	// Глубина проникновения низа этого объекта в верх other на предыдущем
	// кадре: текущая глубина минус шаг падения. Целочисленная проверка
	// столкновений срабатывает с запозданием, поэтому глубина в момент
	// срабатывания может быть почти равна 2, хотя Марио пришёл сверху.
	// При падении сверху на предыдущем кадре объект ещё был выше other
	// (глубина < 1), при касании сбоку он уже стоял на одном уровне с ним.
	const float depth = (me.get_y() + me.get_height()) - them.get_y();
	const float previous_depth = depth - get_speed().v;
	return previous_depth < 1.0f;
}

std::unique_ptr<reo::Perk> Collisionable::create_perk() const {
	return nullptr;
}
