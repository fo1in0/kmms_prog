#pragma once

#include <memory>
#include <vector>

#include <QImage>
#include <QPainter>

#include "game_map.hpp"
#include "qt_game_window.hpp"
#include "qt_ui_obj.hpp"

namespace reo {
	class QtGameMap : public GameMap {
		private:
			QImage frame;
			std::unique_ptr<QtGameWindow> window;

			std::vector<QtUIObject*> objs;

		public:
			QtGameMap(const int height, const int width);
			~QtGameMap();

			void add_obj(QtUIObject*);
			void clear() noexcept override;
			void refresh() noexcept override;
			void remove_obj(QtUIObject*);
			void remove_objs() override;
			void show() const noexcept override;

		private:
			void paint_background(QPainter&) const;
	};
}
