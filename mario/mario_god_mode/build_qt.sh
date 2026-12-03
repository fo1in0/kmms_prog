# Сборка Qt-версии (Qt5 или Qt6, модуль Widgets).
# Если Qt лежит не в системных путях, задайте QT_PREFIX, например:
#   QT_PREFIX=~/Qt/6.6.1/gcc_64 sh build_qt.sh
BUILD_TYPE="Ninja"
BUILD_SUFFIX="ninja"
BUILD_FOLDER="build_qt_${BUILD_SUFFIX}"
SOURCE_FOLDER="src"

mkdir -p "${BUILD_FOLDER}"
cd "${BUILD_FOLDER}"

export GAME_TYPE="Qt"

if [ -n "${QT_PREFIX}" ]; then
	PREFIX_ARG="-DCMAKE_PREFIX_PATH=${QT_PREFIX}"
fi

cmake -G "${BUILD_TYPE}" -DGAME_TYPE="${GAME_TYPE}" ${PREFIX_ARG} "../${SOURCE_FOLDER}"
cmake --build .

cd ..
