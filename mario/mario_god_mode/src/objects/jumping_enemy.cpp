#include "jumping_enemy.hpp"

using reo::JumpingEnemy;

JumpingEnemy::JumpingEnemy(
    const Coord& top_left,
    const int width,
    const int height
)
    : Enemy(top_left, width, height) {

    hspeed = 0;
    vspeed = 0;
}

void JumpingEnemy::process_horizontal_static_collision(
    Rect*
) noexcept {
    return;
}

void JumpingEnemy::process_vertical_static_collision(
    Rect*
) noexcept {

    if (vspeed > 0) {
        top_left.y -= vspeed;
        vspeed = 0;
    }

    vspeed -= JUMP_STRENGTH;
}

void JumpingEnemy::move_horizontally() noexcept {
    return;
}
