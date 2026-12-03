#include "qt_sprite_storage.hpp"

#include <cstdio>

using reo::QtSpriteStorage;
using reo::Sprite;

namespace {
	const char* const FILE_NAMES[] = {
		":/sprites/mario.png",
		":/sprites/enemy.png",
		":/sprites/flying_enemy.png",
		":/sprites/jumping_enemy.png",
		":/sprites/money.png",
		":/sprites/block_brick.png",
		":/sprites/block_question.png",
		":/sprites/block_empty.png",
		":/sprites/ground_top.png",
		":/sprites/ground_fill.png",
		":/sprites/water_top.png",
		":/sprites/water_fill.png",
		":/sprites/platform.png",
		":/sprites/star.png",
		":/sprites/water_walk.png",
	};
}

QtSpriteStorage::QtSpriteStorage() {
	for (int i = 0; i < SPRITES_COUNT; i++) {
		QImage image(FILE_NAMES[i]);

		if (image.isNull()) {
			// Нет файла - рисуем заметную заглушку, а не падаем.
			std::fprintf(stderr, "Sprite not found: %s\n", FILE_NAMES[i]);
			image = QImage(8, 8, QImage::Format_ARGB32_Premultiplied);
			image.fill(Qt::magenta);
		}

		sprites[i] = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
		flipped_sprites[i] = sprites[i].mirrored(false, true);
		mirrored_sprites[i] = sprites[i].mirrored(true, false);
	}
}

QtSpriteStorage& QtSpriteStorage::get_instance() {
	static QtSpriteStorage instance;
	return instance;
}

const QImage& QtSpriteStorage::get(const Sprite sprite) const noexcept {
	return sprites[static_cast<int>(sprite)];
}

const QImage& QtSpriteStorage::get_flipped(const Sprite sprite) const noexcept {
	return flipped_sprites[static_cast<int>(sprite)];
}

const QImage& QtSpriteStorage::get_mirrored(const Sprite sprite) const noexcept {
	return mirrored_sprites[static_cast<int>(sprite)];
}
