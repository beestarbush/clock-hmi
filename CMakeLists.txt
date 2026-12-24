cmake_minimum_required(VERSION 3.20)
project(bee_clock_hmi LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick DBus)
find_package(PkgConfig REQUIRED)
pkg_check_modules(QRENCODE REQUIRED IMPORTED_TARGET libqrencode)

add_executable(clock-hmi
    src/main.cpp
    src/Client.h
    src/Client.cpp
    src/qmlcomponents/MediaImageProvider.h
    src/qmlcomponents/MediaImageProvider.cpp
    src/qmlcomponents/RoundAnimatedImage.h
    src/qmlcomponents/RoundAnimatedImage.cpp
    src/qmlcomponents/QrCodeItem.h
    src/qmlcomponents/QrCodeItem.cpp
)
target_compile_features(clock-hmi PRIVATE cxx_std_20)
target_link_libraries(clock-hmi PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus PkgConfig::QRENCODE)
target_compile_options(clock-hmi PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_compile_definitions(clock-hmi PRIVATE
    BEE_HMI_QML_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/qml"
    BEE_HMI_QML_PATH="${CMAKE_CURRENT_SOURCE_DIR}/qml/Main/Main.qml"
)
