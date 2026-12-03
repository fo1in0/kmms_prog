#pragma once

#include <chrono>

namespace reo {
	// Базовый интерфейс активного перка.
	// Перк сообщает модели, какие свойства он предоставляет,
	// но не управляет Марио напрямую.
	class Perk {
		private:
			using Clock = std::chrono::steady_clock;
			Clock::time_point active_until_ = Clock::time_point::min();

		protected:
			void activate_for(const int duration_ms) noexcept;
			bool has_active_time() const noexcept;

		public:
			virtual ~Perk() = default;

			virtual bool is_working() const noexcept = 0;
			virtual bool prevents_death() const noexcept;
			virtual bool disables_gravity() const noexcept;
			virtual void on_water_contact() noexcept;
			virtual void on_jump() noexcept;
	};
}
