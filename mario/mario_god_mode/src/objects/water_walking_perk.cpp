#include "water_walking_perk.hpp"

using reo::WaterWalkingPerk;

void WaterWalkingPerk::activate(const int duration_ms) noexcept {
	activate_for(duration_ms);
}

bool WaterWalkingPerk::is_working() const noexcept {
	return has_active_time() || standing_on_water_;
}

bool WaterWalkingPerk::disables_gravity() const noexcept {
	return is_working();
}

void WaterWalkingPerk::on_water_contact() noexcept {
	if (has_active_time() || standing_on_water_) {
		standing_on_water_ = true;
	}
}

void WaterWalkingPerk::on_jump() noexcept {
	standing_on_water_ = false;
}
