#include "qt_power_up.hpp"

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtGodModePowerUp;
using reo::QtWaterWalkingPowerUp;

QtGodModePowerUp::QtGodModePowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : GodModePowerUp(top_left, width, height, duration_ms) {}

reo::QtLayer QtGodModePowerUp::get_layer() const noexcept {
	return QtLayer::ITEM;
}

void QtGodModePowerUp::draw(QPainter& painter) const {
	if (!is_active()) {
		return;
	}

	reo::sprite_painter::draw_sprite(
		painter,
		reo::QtSpriteStorage::get_instance().get(reo::Sprite::STAR),
		get_pixel_rect()
	);
}

QtWaterWalkingPowerUp::QtWaterWalkingPowerUp(
	const Coord& top_left, const int width, const int height,
	const int duration_ms
) : WaterWalkingPowerUp(top_left, width, height, duration_ms) {}

reo::QtLayer QtWaterWalkingPowerUp::get_layer() const noexcept {
	return QtLayer::ITEM;
}

void QtWaterWalkingPowerUp::draw(QPainter& painter) const {
	if (!is_active()) {
		return;
	}

	reo::sprite_painter::draw_sprite(
		painter,
		reo::QtSpriteStorage::get_instance().get(reo::Sprite::WATER_WALK),
		get_pixel_rect()
	);
}
