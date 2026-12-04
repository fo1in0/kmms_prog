#pragma once

#include <memory>

#include "perk.hpp"
#include "rect.hpp"
#include "speed.hpp"


namespace reo {

	class Collisionable {
		protected:
			bool is_active_ = true;

		public:
			bool has_collision(Rect*) const noexcept;
			bool is_active() const noexcept;
			virtual ~Collisionable() = default;
			virtual void kill() noexcept;

			virtual Rect get_rect() const noexcept = 0;
			virtual Speed get_speed() const noexcept = 0;

			virtual void process_horizontal_static_collision(Rect*) noexcept = 0;
			virtual void process_vertical_static_collision(Rect*) noexcept = 0;

			// Реакция объекта на столкновение с Марио. Объект меняет только
			// своё состояние, а нужные данные о Марио берёт через абстракцию.
			virtual void process_mario_collision(Collisionable* mario) noexcept;

			// Нейтральное свойство: объект падает вниз. По умолчанию нет.
			virtual bool is_falling() const noexcept;

			// Падает ли этот объект сверху на other: он движется вниз и лишь
			// чуть вошёл в other сверху. Боковое касание не считается.
			bool is_falling_onto(const Collisionable* other) const noexcept;
			virtual std::unique_ptr<Perk> create_perk() const;
	};
}
