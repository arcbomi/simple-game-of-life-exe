cmake_minimum_required(VERSION 3.16)
project(GameOfLife)

set(CMAKE_TOOLCHAIN_FILE "$ENV{USERPROFILE}/scoop/apps/vcpkg/current/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

set(SOURCES
    src/main.cpp
    src/game.cpp
    src/cli.cpp
    src/game_cmd.cpp
    src/config.cpp
    src/i18n.cpp
    src/renderer.cpp
    src/editor.cpp
    src/ui/status.cpp
    src/ui/button.cpp
    src/ui/palette.cpp
    src/ui/ui.cpp
    src/state.cpp
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(GameOfLife ${SOURCES})

target_link_libraries(GameOfLife PRIVATE raylib)
