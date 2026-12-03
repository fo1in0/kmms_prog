#include "console_power_up.hpp"

using reo::ConsoleGodModePowerUp;
using reo::ConsoleWaterWalkingPowerUp;

ConsoleGodModePowerUp::ConsoleGodModePowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : GodModePowerUp(top_left, width, height, duration_ms),
	ConsoleUIObjectRectAdapter(top_left, width, height) {}

char ConsoleGodModePowerUp::get_brush() const noexcept {
	return '*';
}

ConsoleWaterWalkingPowerUp::ConsoleWaterWalkingPowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : WaterWalkingPowerUp(top_left, width, height, duration_ms),
	ConsoleUIObjectRectAdapter(top_left, width, height) {}

char ConsoleWaterWalkingPowerUp::get_brush() const noexcept {
	return 'W';
}
