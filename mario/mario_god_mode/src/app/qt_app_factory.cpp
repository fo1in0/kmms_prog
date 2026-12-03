#include "qt_app_factory.hpp"

#include "qt_control_settings.hpp"
#include "qt_keyboard.hpp"
#include "qt_ui_factory.hpp"

using reo::QtAppFactory;

QtAppFactory::QtAppFactory(int& argc, char** argv)
	: argc_(argc), application(new QApplication(argc_, argv)) {}

reo::OSControlSettings* QtAppFactory::create_control_settings(
	const int height, const int width
) {
	(void)height;
	(void)width;
	return new QtControlSettings();
}

reo::KeyBoard* QtAppFactory::create_keyboard() {
	return new QtKeyboard();
}

reo::UIFactory* QtAppFactory::create_ui_factory(Game* game) {
	return new QtUIFactory(game);
}

int QtAppFactory::get_map_width() const noexcept {
	return 160;
}

std::chrono::milliseconds QtAppFactory::get_frame_delay() const noexcept {
	return std::chrono::milliseconds(16);
}
