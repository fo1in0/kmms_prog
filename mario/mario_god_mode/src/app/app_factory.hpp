#pragma once

#include <chrono>

#include "game.hpp"
#include "keyboard.hpp"
#include "os_control_settings.hpp"
#include "ui_factory.hpp"

namespace reo {
	class AppFactory {
		public:
			virtual ~AppFactory() = default;

			virtual OSControlSettings* create_control_settings(
				const int height, const int width) = 0;
			virtual KeyBoard* create_keyboard() = 0;
			virtual UIFactory* create_ui_factory(Game* game) = 0;

			virtual int get_map_width() const noexcept = 0;
			virtual std::chrono::milliseconds get_frame_delay() const noexcept = 0;
	};
}
