#pragma once

#include <cmath>

#include "enemy.hpp"

namespace reo {

class FlyingEnemy : public Enemy {

private:
    float start_x;

public:
    FlyingEnemy(
        const Coord& top_left,
        const int width,
        const int height
    );

    void move_horizontally() noexcept override;
    void move_vertically() noexcept override;

    void process_horizontal_static_collision(Rect*) noexcept override;
    void process_vertical_static_collision(Rect*) noexcept override;

    void move_map_left() noexcept override;
    void move_map_right() noexcept override;
};

}
