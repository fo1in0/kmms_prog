cmake_minimum_required(VERSION 3.2...3.27.5)

project(mario_god_mode)

SET(CMAKE_CXX_FLAGS "-finput-charset=utf-8 -fexec-charset=utf-8")
set(CMAKE_CXX_STANDARD 17)

set(SOURCES main.cpp)

if(GAME_TYPE STREQUAL "Qt")
	# Спрайты лежат в resources/ и вкладываются в exe через qrc.
	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTORCC ON)

	find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
	find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

	list(APPEND SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../resources/sprites.qrc")
endif()

add_executable(${PROJECT_NAME} ${SOURCES})

add_subdirectory(app)
add_subdirectory(os_controls)
add_subdirectory(controller)
add_subdirectory(levels)
add_subdirectory(model)
add_subdirectory(objects)
add_subdirectory(ui)
add_subdirectory(util)

if(GAME_TYPE STREQUAL "WindowsConsole")
	target_compile_definitions(${PROJECT_NAME} PRIVATE WINDOWS_CONSOLE)
elseif(GAME_TYPE STREQUAL "LinuxConsole")
	target_link_libraries(${PROJECT_NAME} ncurses pthread)
	target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX_CONSOLE)
elseif(GAME_TYPE STREQUAL "Qt")
	target_link_libraries(${PROJECT_NAME} Qt${QT_VERSION_MAJOR}::Widgets)
	target_compile_definitions(${PROJECT_NAME} PRIVATE QT_GAME)
endif()
