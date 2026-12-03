/**
	Чтение клавиатуры средствами Qt.

	Игровой цикл (main.cpp) и контроллер не знают о Qt: они, как и раньше,
	спрашивают у KeyBoard get_user_input(). Класс слушает события клавиш
	на уровне приложения (event filter), запоминает, что нажато, и по запросу
	отдаёт одно значение UserInput.

	Управление (направления - как в windows/linux версиях: "карта едет в сторону,
	противоположную Марио"):
		A, <-      - Марио бежит влево   (MAP_RIGHT)
		D, ->      - Марио бежит вправо  (MAP_LEFT)
		Space, W, ↑ - прыжок
		Q, Esc     - выход (и закрытие окна)
	Раскладка не важна: русские буквы Ф, В, Ц, Й работают так же.
*/

#pragma once

#include <QObject>

#include "keyboard.hpp"

namespace reo {
	class QtKeyboard : public QObject, public KeyBoard {
		private:
			// Сколько кадров подряд отдавать MARIO_JUMP после нажатия прыжка.
			// Movable::jump() срабатывает только при vspeed == 0, а на земле
			// это выполняется не в каждом кадре, поэтому одной попытки мало.
			static constexpr int JUMP_ATTEMPTS = 3;

			enum class Direction {
				NONE,
				LEFT,
				RIGHT
			};

			bool left_down = false;
			bool right_down = false;
			// Нажатие, которое началось и закончилось между двумя кадрами.
			bool left_tapped = false;
			bool right_tapped = false;
			Direction last_direction = Direction::NONE;

			int jump_attempts_left = 0;
			bool exit_requested = false;

		public:
			explicit QtKeyboard(QObject* parent = nullptr);

			UserInput get_user_input() override;
			void off() override;
			void on() override;

		protected:
			bool eventFilter(QObject* watched, QEvent* event) override;

		private:
			void release_all() noexcept;
	};
}
