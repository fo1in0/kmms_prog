#include "third_level.hpp"

#include <memory>

#include "box_content.hpp"
#include "god_mode_power_up.hpp"

using reo::ThirdLevel;

ThirdLevel::ThirdLevel(UIFactory* ui_factory)
    : GameLevel(ui_factory) {
    init_data();
}

bool ThirdLevel::is_final() const noexcept {
    return true;
}

reo::GameLevel* ThirdLevel::get_next() {
    return next;
}


void ThirdLevel::init_data() {
    ui_factory->create_mario({39, 10}, 3, 3);

    // Ящик со звездой в начале уровня: ударь его снизу (прыжок),
    // подбери звезду - и до конца уровня Марио бессмертен.
    // Ящик создаётся ДО финального корабля: финиш должен остаться
    // последним статическим объектом.
    ui_factory->create_full_box(
        {30, 15}, 5, 3, std::make_unique<GodModeBoxContent>(GodModePowerUp::FOREVER)
    );

    // Ящик с хождением по воде рядом со звездой (левее): бонус на 20 секунд.
    ui_factory->create_full_box(
        {24, 15}, 5, 3, std::make_unique<WaterWalkingBoxContent>()
    );

    // Ящики со случайным содержимым: деньги или бонус
    // (бессмертие на 15 с / хождение по воде на 20 с).
    ui_factory->create_full_box(
        {105, 15}, 5, 3, std::make_unique<RandomBoxContent>()
    );
    ui_factory->create_full_box(
        {140, 12}, 5, 3, std::make_unique<RandomBoxContent>()
    );

    ui_factory->create_ship({20, 25}, 35, 2);
    ui_factory->create_ship({60, 23}, 25, 2);
    ui_factory->create_ship({95, 25}, 25, 2);
    ui_factory->create_ship({130, 22}, 25, 2);
    ui_factory->create_ship({165, 25}, 25, 2);

    ui_factory->create_floating_platform({48, 18}, 8, 2);
    ui_factory->create_floating_platform({82, 17}, 8, 2);
    ui_factory->create_floating_platform({118, 16}, 8, 2);
    ui_factory->create_floating_platform({153, 18}, 8, 2);

    ui_factory->create_enemy({35, 5}, 3, 2);
    ui_factory->create_enemy({67, 5}, 3, 2);
    ui_factory->create_enemy({101, 5}, 3, 2);
    ui_factory->create_enemy({137, 5}, 3, 2);
    ui_factory->create_enemy({173, 5}, 3, 2);

    ui_factory->create_jumping_enemy({52, 10}, 3, 2);
    ui_factory->create_jumping_enemy({110, 10}, 3, 2);
    ui_factory->create_jumping_enemy({158, 10}, 3, 2);

    ui_factory->create_flying_enemy({75, 12}, 3, 2);
    ui_factory->create_flying_enemy({125, 12}, 3, 2);
    ui_factory->create_flying_enemy({170, 12}, 3, 2);

    ui_factory->create_ship({195, 23}, 5, 2);
}
