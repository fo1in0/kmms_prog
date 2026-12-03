if(GAME_TYPE STREQUAL "WindowsConsole")
	set(APP_FACTORY_SOURCE windows_app_factory.cpp)
elseif(GAME_TYPE STREQUAL "LinuxConsole")
	set(APP_FACTORY_SOURCE linux_app_factory.cpp)
elseif(GAME_TYPE STREQUAL "Qt")
	set(APP_FACTORY_SOURCE qt_app_factory.cpp)
endif()

target_sources(${PROJECT_NAME}
	PRIVATE
		${APP_FACTORY_SOURCE}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
