#pragma once

#include <array>

#include <QImage>

namespace reo {
	enum class Sprite {
		MARIO,
		ENEMY,
		FLYING_ENEMY,
		JUMPING_ENEMY,
		MONEY,
		BLOCK_BRICK,
		BLOCK_QUESTION,
		BLOCK_EMPTY,
		GROUND_TOP,
		GROUND_FILL,
		WATER_TOP,
		WATER_FILL,
		PLATFORM,
		STAR,
		WATER_WALK,
		COUNT_
	};

	class QtSpriteStorage {
		private:
			static constexpr int SPRITES_COUNT = static_cast<int>(Sprite::COUNT_);

			std::array<QImage, SPRITES_COUNT> sprites;
			std::array<QImage, SPRITES_COUNT> flipped_sprites;
			std::array<QImage, SPRITES_COUNT> mirrored_sprites;

		private:
			QtSpriteStorage();

		public:
			QtSpriteStorage(const QtSpriteStorage&) = delete;
			QtSpriteStorage& operator=(const QtSpriteStorage&) = delete;

			static QtSpriteStorage& get_instance();

			const QImage& get(const Sprite sprite) const noexcept;
			const QImage& get_flipped(const Sprite sprite) const noexcept;
			const QImage& get_mirrored(const Sprite sprite) const noexcept;
	};
}
