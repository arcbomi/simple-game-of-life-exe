cmake_minimum_required(VERSION 3.16)
project(GameOfLife)

# Specify the vcpkg toolchain file if needed
set(CMAKE_TOOLCHAIN_FILE "$ENV{USERPROFILE}/scoop/apps/vcpkg/current/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

# Require C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find raylib (ensure it's installed via system package manager or vcpkg)
find_package(raylib CONFIG REQUIRED)

# Source files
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

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
# Project include folder for relocated headers (created but not yet used)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# NOTE: We created a `src/` directory for organizing implementation files.
# To migrate sources, move .cpp files into `src/` and update the `SOURCES`
# list above (prefix filenames with "src/"). We keep the current layout
# unchanged for now so existing builds and paths continue to work.

# Add the executable
add_executable(GameOfLife ${SOURCES})

# Link raylib library
# PRIVATE ensures raylib is not propagated to other targets
target_link_libraries(GameOfLife PRIVATE raylib)

# Additional compiler options (optional)
# target_compile_options(GameOfLife PRIVATE -Wall -Wextra -pedantic)
