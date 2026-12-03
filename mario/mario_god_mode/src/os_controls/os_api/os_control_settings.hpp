#pragma once

namespace reo {
	class OSControlSettings {
		public:
			virtual ~OSControlSettings() = default;

			virtual void init() = 0;
			virtual void set_cursor_start_position() = 0;

			virtual bool prepare_frame() { return true; }

			virtual void finish() {}
	};
}
