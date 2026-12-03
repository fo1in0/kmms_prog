#include "windows_app_factory.hpp"

#include "windows_control_settings.hpp"
#include "windows_keyboard.hpp"
#include "console_ui_factory.hpp"

using reo::WindowsAppFactory;

reo::OSControlSettings* WindowsAppFactory::create_control_settings(
	const int height, const int width
) {
	(void)height;
	(void)width;
	return new WindowsControlSettings();
}

reo::KeyBoard* WindowsAppFactory::create_keyboard() {
	return new WindowsKeyBoard();
}

reo::UIFactory* WindowsAppFactory::create_ui_factory(Game* game) {
	return new ConsoleUIFactory(game);
}

int WindowsAppFactory::get_map_width() const noexcept {
	return 200;
}

std::chrono::milliseconds WindowsAppFactory::get_frame_delay() const noexcept {
	return std::chrono::milliseconds(10);
}
