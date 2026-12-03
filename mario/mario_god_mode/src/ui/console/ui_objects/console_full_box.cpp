#include <utility>
#include "console_full_box.hpp"

using reo::ConsoleFullBox;

ConsoleFullBox::ConsoleFullBox(
	const Coord& top_left, 
	const int width, const int height,
	UIFactory* ui_factory,
	std::unique_ptr<BoxContent> content
) : FullBox(top_left, width, height, ui_factory, std::move(content)) {}

char ConsoleFullBox::get_brush() const noexcept {
	if (is_active_) {
		return '?';
	} else {
		return '-';
	}
}
