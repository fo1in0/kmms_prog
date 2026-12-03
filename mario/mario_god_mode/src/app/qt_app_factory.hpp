#pragma once

#include "app_factory.hpp"

#include <memory>

#include <QApplication>

namespace reo {
	class QtAppFactory : public AppFactory {
		private:
			// QApplication хранит ссылку на argc, поэтому держим копию здесь.
			int argc_;
			std::unique_ptr<QApplication> application;

		public:
			// QApplication должен существовать до создания клавиатуры и окна.
			QtAppFactory(int& argc, char** argv);
			OSControlSettings* create_control_settings(
				const int height, const int width) override;
			KeyBoard* create_keyboard() override;
			UIFactory* create_ui_factory(Game* game) override;

			int get_map_width() const noexcept override;
			std::chrono::milliseconds get_frame_delay() const noexcept override;
	};
}
