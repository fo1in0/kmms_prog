#pragma once

#include "bonus_type.hpp"
#include "box.hpp"
#include "collisionable.hpp"
#include "ui_factory.hpp"

namespace biv {
	class FullBox : public Box, public Collisionable {
		protected:
			UIFactory* ui_factory;
			BonusType content;

		public:
			// Шанс (в процентах), что из RANDOM-ящика выпадет бонус, а не деньги.
			static constexpr int BONUS_CHANCE_PERCENT = 35;

			FullBox(
				const Coord& top_left, 
				const int width, const int height,
				UIFactory* ui_factory,
				const BonusType content = BonusType::MONEY
			);
			
			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;
			
			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

		private:
			BonusType choose_content() const;
	};
}
