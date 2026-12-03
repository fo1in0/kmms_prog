@echo off

rem Если Qt не найден, задайте путь до него (папка с lib\cmake), например:
rem   set QT_PREFIX=C:\Qt\6.6.1\mingw_64

set BUILD_TYPE=Ninja
set BUILD_SUFFIX=ninja

chcp 65001

set BUILD_FOLDER=build_qt_%BUILD_SUFFIX%
set SOURCE_FOLDER=src

if not exist %BUILD_FOLDER% mkdir %BUILD_FOLDER%

cd %BUILD_FOLDER%

set GAME_TYPE=Qt

if defined QT_PREFIX (
	cmake -G %BUILD_TYPE% -DGAME_TYPE=%GAME_TYPE% -DCMAKE_PREFIX_PATH=%QT_PREFIX% ..\%SOURCE_FOLDER%
) else (
	cmake -G %BUILD_TYPE% -DGAME_TYPE=%GAME_TYPE% ..\%SOURCE_FOLDER%
)
cmake --build .

cd ..
