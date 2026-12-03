#include "qt_game_map.hpp"

#include <algorithm>

#include <QCoreApplication>
#include <QRect>

#include "qt_metrics.hpp"
#include "qt_sprite_painter.hpp"
#include "qt_sprite_storage.hpp"

using reo::QtGameMap;

namespace {
	const QColor SKY_COLOR(92, 148, 252);
	const int WATER_ROWS = 3;
}

QtGameMap::QtGameMap(const int height, const int width)
	: GameMap(height, width) {
	frame = QImage(
		width * QtMetrics::CELL_WIDTH,
		height * QtMetrics::CELL_HEIGHT,
		QImage::Format_RGB32
	);

	window = std::make_unique<QtGameWindow>(frame.size());
	window->show();

	clear();
}

QtGameMap::~QtGameMap() = default;

void QtGameMap::add_obj(QtUIObject* obj) {
	objs.push_back(obj);
}

void QtGameMap::clear() noexcept {
	QPainter painter(&frame);
	paint_background(painter);
}

void QtGameMap::refresh() noexcept {
	QPainter painter(&frame);
	paint_background(painter);

	const QRect visible = frame.rect();

	for (const QtLayer layer: {QtLayer::TERRAIN, QtLayer::ITEM, QtLayer::CHARACTER}) {
		for (const QtUIObject* obj: objs) {
			if (obj->get_layer() != layer) {
				continue;
			}

			const QRect area = QtMetrics::to_pixels(
				obj->get_left(), obj->get_top(), obj->get_right(), obj->get_bottom()
			);
			if (area.intersects(visible)) {
				obj->draw(painter);
			}
		}
	}
}

void QtGameMap::remove_obj(QtUIObject* obj) {
	objs.erase(std::remove(objs.begin(), objs.end(), obj), objs.end());
}

void QtGameMap::remove_objs() {
	objs.clear();
}

void QtGameMap::show() const noexcept {
	window->set_frame(frame);
	window->repaint();

	// Главный цикл игры не отдаёт управление Qt, поэтому события окна
	// (клавиши, закрытие) обрабатываем здесь, раз в кадр.
	QCoreApplication::processEvents();
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
void QtGameMap::paint_background(QPainter& painter) const {
	painter.fillRect(frame.rect(), SKY_COLOR);

	// Вода внизу карты (как строки '~' в консольной версии).
	const QtSpriteStorage& storage = QtSpriteStorage::get_instance();
	const int water_top = (height - WATER_ROWS) * QtMetrics::CELL_HEIGHT;
	const QImage& top = storage.get(Sprite::WATER_TOP);

	sprite_painter::draw_tiled(
		painter, top, QRect(0, water_top, frame.width(), top.height())
	);
	sprite_painter::draw_tiled(
		painter,
		storage.get(Sprite::WATER_FILL),
		QRect(
			0, water_top + top.height(),
			frame.width(), frame.height() - water_top - top.height()
		)
	);
}
