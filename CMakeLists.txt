cmake_minimum_required(VERSION 3.20)
project(bee_clock_hmi LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

if(NOT DEFINED BEE_VERSION OR BEE_VERSION STREQUAL "")
    find_package(Git QUIET)
    set(_bee_tag "0.0.0")
    set(_bee_hash "unknown")
    set(_bee_dirty "")
    if(GIT_FOUND)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" describe --tags --abbrev=0
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _tag_rc
            OUTPUT_VARIABLE _tag_out
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if(_tag_rc EQUAL 0 AND NOT _tag_out STREQUAL "")
            string(REGEX REPLACE "^v" "" _bee_tag "${_tag_out}")
        endif()
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" rev-parse --short HEAD
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _hash_rc
            OUTPUT_VARIABLE _hash_out
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if(_hash_rc EQUAL 0 AND NOT _hash_out STREQUAL "")
            set(_bee_hash "${_hash_out}")
        endif()
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" status --porcelain
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _dirty_rc
            OUTPUT_VARIABLE _dirty_out
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if(_dirty_rc EQUAL 0 AND NOT _dirty_out STREQUAL "")
            set(_bee_dirty "-dirty")
        endif()
    endif()
    set(BEE_VERSION "${_bee_tag}-${_bee_hash}${_bee_dirty}" CACHE STRING "Bee build version" FORCE)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick DBus)
find_package(PkgConfig REQUIRED)
pkg_check_modules(QRENCODE REQUIRED IMPORTED_TARGET libqrencode)

set(BEE_HMI_QML_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/qml" CACHE STRING "Runtime path to QML root directory")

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
    BEE_VERSION="${BEE_VERSION}"
    BEE_HMI_QML_ROOT="${BEE_HMI_QML_ROOT}"
    BEE_HMI_QML_PATH="${BEE_HMI_QML_ROOT}/Main/Main.qml"
)

include(GNUInstallDirs)
install(TARGETS clock-hmi RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(DIRECTORY qml/ DESTINATION "${CMAKE_INSTALL_DATADIR}/bee/clock-hmi/qml")
