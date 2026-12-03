#include "water_walking_power_up.hpp"

#include "water_walking_perk.hpp"
#include "mario.hpp"

#include <memory>

using reo::WaterWalkingPowerUp;

WaterWalkingPowerUp::WaterWalkingPowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : PowerUp(top_left, width, height), duration_ms_(duration_ms) {}

std::unique_ptr<reo::Perk> WaterWalkingPowerUp::create_perk() const {
	auto perk = std::make_unique<reo::WaterWalkingPerk>();
	perk->activate(duration_ms_);
	return perk;
}

