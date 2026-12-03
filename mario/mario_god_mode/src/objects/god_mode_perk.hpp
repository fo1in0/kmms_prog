#pragma once

#include "perk.hpp"

namespace reo {
	// Бессмертие: Марио не погибает от столкновений и падения за карту.
	class GodModePerk : public Perk {
		public:
			static constexpr int FOREVER = -1;

			void activate(const int duration_ms = FOREVER) noexcept;
			bool prevents_death() const noexcept override;
			bool is_working() const noexcept override;
	};
}
