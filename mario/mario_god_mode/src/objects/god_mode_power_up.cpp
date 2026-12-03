#include "god_mode_power_up.hpp"

#include "god_mode_perk.hpp"
#include "mario.hpp"

#include <memory>

using reo::GodModePowerUp;

GodModePowerUp::GodModePowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : PowerUp(top_left, width, height), duration_ms_(duration_ms) {}

std::unique_ptr<reo::Perk> GodModePowerUp::create_perk() const {
	auto perk = std::make_unique<reo::GodModePerk>();
	perk->activate(duration_ms_);
	return perk;
}

