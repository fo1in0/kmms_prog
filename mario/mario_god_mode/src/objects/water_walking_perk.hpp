#pragma once

#include "perk.hpp"

namespace reo {
	// Хождение по воде реализуется отключением гравитации у Марио
	// в момент касания поверхности воды. Если таймер закончился,
	// находясь на воде, эффект сохраняется до прыжка.
	class WaterWalkingPerk : public Perk {
		private:
			bool standing_on_water_ = false;

		public:
			void activate(const int duration_ms) noexcept;
			bool is_working() const noexcept override;
			bool disables_gravity() const noexcept override;

			// События без передачи Марио: перк хранит только своё состояние.
			void on_water_contact() noexcept override;
			void on_jump() noexcept override;
	};
}
