#include "god_mode_perk.hpp"

using reo::GodModePerk;

void GodModePerk::activate(const int duration_ms) noexcept {
	activate_for(duration_ms);
}

bool GodModePerk::prevents_death() const noexcept {
	return has_active_time();
}

bool GodModePerk::is_working() const noexcept {
	return prevents_death();
}
