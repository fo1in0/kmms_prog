#pragma once

#include "enemy.hpp"

namespace reo {

class JumpingEnemy : public Enemy {

private:
    static constexpr float JUMP_STRENGTH = 1.0f;

public:
    JumpingEnemy(
        const Coord& top_left,
        const int width,
        const int height
    );

    void move_horizontally() noexcept override;
    void process_horizontal_static_collision(Rect*) noexcept override;
    void process_vertical_static_collision(Rect*) noexcept override;
};

}
