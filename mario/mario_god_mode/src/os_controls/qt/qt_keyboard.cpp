#include "qt_keyboard.hpp"

#include <QCoreApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QString>

using reo::QtKeyboard;
using reo::UserInput;

namespace {
	enum class Key {
		OTHER,
		LEFT,
		RIGHT,
		JUMP,
		EXIT
	};

	// Русские буквы на тех же физических клавишах, что A, D, W и Q.
	bool is_letter(const QKeyEvent* event, const int latin_key, const char16_t cyrillic) {
		if (event->key() == latin_key) {
			return true;
		}
		const QString text = event->text().toLower();
		return text.size() == 1 && text[0].unicode() == cyrillic;
	}

	Key to_key(const QKeyEvent* event) {
		if (event->key() == Qt::Key_Left || is_letter(event, Qt::Key_A, u'\u0444')) {
			return Key::LEFT;
		}
		if (event->key() == Qt::Key_Right || is_letter(event, Qt::Key_D, u'\u0432')) {
			return Key::RIGHT;
		}
		if (
			event->key() == Qt::Key_Space
			|| event->key() == Qt::Key_Up
			|| is_letter(event, Qt::Key_W, u'\u0446')
		) {
			return Key::JUMP;
		}
		if (event->key() == Qt::Key_Escape || is_letter(event, Qt::Key_Q, u'\u0439')) {
			return Key::EXIT;
		}
		return Key::OTHER;
	}
}

QtKeyboard::QtKeyboard(QObject* parent) : QObject(parent) {}

UserInput QtKeyboard::get_user_input() {
	if (exit_requested) {
		return UserInput::EXIT;
	}

	if (jump_attempts_left > 0) {
		jump_attempts_left--;
		return UserInput::MARIO_JUMP;
	}

	const bool left = left_down || left_tapped;
	const bool right = right_down || right_tapped;
	left_tapped = false;
	right_tapped = false;

	Direction direction = Direction::NONE;
	if (left && right) {
		direction = last_direction;
	} else if (left) {
		direction = Direction::LEFT;
	} else if (right) {
		direction = Direction::RIGHT;
	}

	switch (direction) {
		case Direction::LEFT:
			return UserInput::MAP_RIGHT;
		case Direction::RIGHT:
			return UserInput::MAP_LEFT;
		default:
			return UserInput::NO_INPUT;
	}
}

void QtKeyboard::on() {
	if (QCoreApplication* app = QCoreApplication::instance()) {
		app->installEventFilter(this);
	}
}

void QtKeyboard::off() {
	// Вызывается при перезапуске уровня: сбрасываем отложенные действия.
	// Реально удерживаемые клавиши остаются, их состояние дадут события Qt.
	jump_attempts_left = 0;
	left_tapped = false;
	right_tapped = false;
}

// ----------------------------------------------------------------------------
// 									PROTECTED
// ----------------------------------------------------------------------------
bool QtKeyboard::eventFilter(QObject* watched, QEvent* event) {
	// Все операции ниже идемпотентны: Qt может показать фильтру одно и то же
	// событие дважды (окно и виджет внутри него).
	switch (event->type()) {
		case QEvent::KeyPress:
		case QEvent::KeyRelease: {
			const QKeyEvent* key_event = static_cast<QKeyEvent*>(event);
			const bool pressed = event->type() == QEvent::KeyPress;

			// При удержании клавиши ОС присылает повторные события.
			// Повтор отпускания игнорируем, повтор нажатия - это "всё ещё нажата".
			if (!pressed && key_event->isAutoRepeat()) {
				break;
			}
			const bool fresh_press = pressed && !key_event->isAutoRepeat();

			switch (to_key(key_event)) {
				case Key::LEFT:
					left_down = pressed;
					if (fresh_press) {
						left_tapped = true;
						last_direction = Direction::LEFT;
					}
					break;
				case Key::RIGHT:
					right_down = pressed;
					if (fresh_press) {
						right_tapped = true;
						last_direction = Direction::RIGHT;
					}
					break;
				case Key::JUMP:
					if (fresh_press) {
						jump_attempts_left = JUMP_ATTEMPTS;
					}
					break;
				case Key::EXIT:
					if (fresh_press) {
						exit_requested = true;
					}
					break;
				default:
					break;
			}
			break;
		}
		case QEvent::Close:
			// Закрыли окно крестиком.
			if (watched->isWidgetType()) {
				exit_requested = true;
			}
			break;
		case QEvent::WindowDeactivate:
		case QEvent::ApplicationDeactivate:
			// Окно потеряло фокус: отпускание клавиши мы уже не увидим.
			release_all();
			break;
		default:
			break;
	}

	return false;
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
void QtKeyboard::release_all() noexcept {
	left_down = false;
	right_down = false;
	left_tapped = false;
	right_tapped = false;
	jump_attempts_left = 0;
}
