#pragma once

#include "app_factory.hpp"

namespace reo {
	class WindowsAppFactory : public AppFactory {

		public:
			OSControlSettings* create_control_settings(
				const int height, const int width) override;
			KeyBoard* create_keyboard() override;
			UIFactory* create_ui_factory(Game* game) override;

			int get_map_width() const noexcept override;
			std::chrono::milliseconds get_frame_delay() const noexcept override;
	};
}
