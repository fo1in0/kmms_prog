#include "linux_app_factory.hpp"

#include "linux_control_settings.hpp"
#include "linux_keyboard.hpp"
#include "console_ui_factory.hpp"

using reo::LinuxAppFactory;

reo::OSControlSettings* LinuxAppFactory::create_control_settings(
	const int height, const int width
) {
	return new LinuxControlSettings(height, width);
}

reo::KeyBoard* LinuxAppFactory::create_keyboard() {
	return new LinuxKeyboard();
}

reo::UIFactory* LinuxAppFactory::create_ui_factory(Game* game) {
	return new ConsoleUIFactory(game);
}

int LinuxAppFactory::get_map_width() const noexcept {
	return 200;
}

std::chrono::milliseconds LinuxAppFactory::get_frame_delay() const noexcept {
	return std::chrono::milliseconds(50);
}
