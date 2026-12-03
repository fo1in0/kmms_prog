#pragma once

#include <QImage>
#include <QWidget>

namespace reo {
	// Окно игры. Только показывает готовый кадр; клавиши читает QtKeyboard.
	class QtGameWindow : public QWidget {
		private:
			QImage frame;

		public:
			explicit QtGameWindow(const QSize& frame_size, QWidget* parent = nullptr);

			void set_frame(const QImage& new_frame);

		protected:
			void paintEvent(QPaintEvent*) override;
	};
}
