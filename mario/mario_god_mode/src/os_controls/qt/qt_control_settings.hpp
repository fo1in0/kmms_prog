#pragma once

#include "os_control_settings.hpp"

namespace reo {
	// В Qt нет консоли: настраивать терминал и курсор не нужно.
	// Класс нужен только, чтобы игровой цикл вызывал init() и
	// set_cursor_start_position() одинаково во всех версиях игры.
	class QtControlSettings : public OSControlSettings {
		public:
			void init() override;
			void set_cursor_start_position() override;
	};
}
