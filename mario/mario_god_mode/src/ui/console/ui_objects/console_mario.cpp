#include "console_mario.hpp"

using reo::ConsoleMario;

ConsoleMario::ConsoleMario(const Coord& top_left, const int width, const int height) 
	: Mario(top_left, width, height) {}

char ConsoleMario::get_brush() const noexcept {
	if (is_immortal()) {
		return 'M';
	}
	if (can_walk_on_water()) {
		return 'w';
	}
	return '@';
}
