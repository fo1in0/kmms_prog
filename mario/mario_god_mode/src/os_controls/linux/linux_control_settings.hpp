#pragma once

#include "os_control_settings.hpp"

namespace reo {
	class LinuxControlSettings : public OSControlSettings {
		private:
			int height;
			int width;
			bool is_too_small = false;
			
		public:
			LinuxControlSettings(const int height, const int width);
			
			void init() override;
			void set_cursor_start_position() override;
			bool prepare_frame() override;
			void finish() override;
	};
}
