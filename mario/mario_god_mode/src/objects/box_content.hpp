#pragma once

namespace reo {
	class UIFactory;
	class Coord;

	// Полиморфное содержимое ящика. Каждый наследник сам решает,
	// какой объект создать после удара Марио по ящику.
	class BoxContent {
		public:
			virtual ~BoxContent() = default;
			virtual void spawn(UIFactory& factory, const Coord& position) const noexcept = 0;
	};

	class MoneyBoxContent final : public BoxContent {
		public:
			void spawn(UIFactory& factory, const Coord& position) const noexcept override;
	};

	class GodModeBoxContent final : public BoxContent {
		public:
			explicit GodModeBoxContent(
				const int duration_ms = 15000
			) noexcept;

			void spawn(UIFactory& factory, const Coord& position) const noexcept override;

		private:
			int duration_ms_;
	};

	class WaterWalkingBoxContent final : public BoxContent {
		public:
			explicit WaterWalkingBoxContent(
				const int duration_ms = 20000
			) noexcept;

			void spawn(UIFactory& factory, const Coord& position) const noexcept override;

		private:
			int duration_ms_;
	};

	class RandomBoxContent final : public BoxContent {
		public:
			static constexpr int BONUS_CHANCE_PERCENT = 35;

			// Сохраняет прежнюю вероятность: 65% деньги, 17.5% GodMode,
			// 17.5% хождение по воде.
			void spawn(UIFactory& factory, const Coord& position) const noexcept override;
	};
}
