#include "perk.hpp"

using reo::Perk;

void Perk::activate_for(const int duration_ms) noexcept {
	if (duration_ms < 0) {
		active_until_ = std::chrono::steady_clock::time_point::max();
		return;
	}

	active_until_ = std::chrono::steady_clock::now()
		+ std::chrono::milliseconds(duration_ms);
}

bool Perk::has_active_time() const noexcept {
	return std::chrono::steady_clock::now() < active_until_;
}

bool Perk::prevents_death() const noexcept {
	return false;
}

bool Perk::disables_gravity() const noexcept {
	return false;
}

void Perk::on_water_contact() noexcept {}

void Perk::on_jump() noexcept {}
