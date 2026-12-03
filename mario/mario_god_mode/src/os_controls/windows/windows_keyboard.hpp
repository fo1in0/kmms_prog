#pragma once

#include "keyboard.hpp"

namespace reo {
	class WindowsKeyBoard : public KeyBoard {
		public:
			UserInput get_user_input() override;
			void on() override;
			void off() override;
	};
}
