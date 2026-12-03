#include "qt_mario.hpp"

#include <chrono>

#include <QColor>
#include <QPainter>

#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtMario;

namespace {
	// Копия спрайта, закрашенная полупрозрачным цветом только по самому Марио.
	QImage tinted(const QImage& sprite, const QColor& color) {
		QImage result = sprite;
		QPainter painter(&result);
		painter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
		painter.fillRect(result.rect(), color);
		return result;
	}
}

QtMario::QtMario(const Coord& top_left, const int width, const int height)
	: Mario(top_left, width, height) {}

reo::QtLayer QtMario::get_layer() const noexcept {
	return QtLayer::CHARACTER;
}

void QtMario::draw(QPainter& painter) const {
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();
	// Спрайт нарисован лицом вправо, при беге влево отражаем его
	const QImage& sprite = is_facing_right()
		? storage.get(Sprite::MARIO)
		: storage.get_mirrored(Sprite::MARIO);
	if (is_immortal()) {
		// Бессмертие: цвет Марио переливается по кругу.
		const auto now = std::chrono::steady_clock::now().time_since_epoch();
		const int ms = static_cast<int>(
			std::chrono::duration_cast<std::chrono::milliseconds>(now).count() % 100000
		);
		sprite_painter::draw_sprite(
			painter, tinted(sprite, QColor::fromHsv((ms / 3) % 360, 255, 255, 140)),
			get_pixel_rect()
		);
	} else if (can_walk_on_water()) {
		// Хождение по воде: голубоватый оттенок.
		sprite_painter::draw_sprite(
			painter, tinted(sprite, QColor(60, 188, 252, 130)), get_pixel_rect()
		);
	} else {
		sprite_painter::draw_sprite(painter, sprite, get_pixel_rect());
	}
}
