target_sources(${PROJECT_NAME}
	PRIVATE
		full_box.cpp
		box_content.cpp
		enemy.cpp
		flying_enemy.cpp
		jumping_enemy.cpp
		floating_platform.cpp
		mario.cpp
		perk.cpp
		god_mode_perk.cpp
		water_walking_perk.cpp
		money.cpp
		power_up.cpp
		god_mode_power_up.cpp
		water_walking_power_up.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
