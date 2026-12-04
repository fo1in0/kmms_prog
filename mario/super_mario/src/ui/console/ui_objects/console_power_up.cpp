#include "console_power_up.hpp"

using biv::ConsolePowerUp;

ConsolePowerUp::ConsolePowerUp(
	const Coord& top_left, const int width, const int height,
	const BonusType type
) : PowerUp(top_left, width, height, type) {}

char ConsolePowerUp::get_brush() const noexcept {
	// '*' - звезда (бессмертие), 'W' - хождение по воде.
	return get_type() == BonusType::WATER_WALKING ? 'W' : '*';
}
