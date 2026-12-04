#pragma once

#include <memory>

#include "box.hpp"
#include "box_content.hpp"
#include "collisionable.hpp"
#include "ui_factory.hpp"

namespace reo {
	class FullBox : public Box, public Collisionable {
		protected:
			UIFactory* ui_factory;
			std::unique_ptr<BoxContent> content_;

		public:
			FullBox(
				const Coord& top_left,
				const int width, const int height,
				UIFactory* ui_factory,
				std::unique_ptr<BoxContent> content
			);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;

		private:
			void hit_from_below() noexcept;
	};
}
