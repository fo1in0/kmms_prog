#include "qt_game_window.hpp"

#include <algorithm>

#include <QPainter>

using reo::QtGameWindow;

QtGameWindow::QtGameWindow(const QSize& frame_size, QWidget* parent)
	: QWidget(parent) {
	setWindowTitle("Super Mario");
	setAttribute(Qt::WA_OpaquePaintEvent);
	setMinimumSize(frame_size);
	resize(frame_size * 2);
}

void QtGameWindow::set_frame(const QImage& new_frame) {
	frame = new_frame;
}

void QtGameWindow::paintEvent(QPaintEvent*) {
	QPainter painter(this);
	painter.fillRect(rect(), Qt::black);

	if (frame.isNull()) {
		return;
	}

	// Целый коэффициент: пиксели остаются квадратными и чёткими.
	const int scale = std::max(
		1, std::min(width() / frame.width(), height() / frame.height())
	);
	const QSize size = frame.size() * scale;
	const QPoint top_left(
		(width() - size.width()) / 2, (height() - size.height()) / 2
	);

	painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
	painter.drawImage(QRect(top_left, size), frame);
}
