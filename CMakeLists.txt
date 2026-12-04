cmake_minimum_required(VERSION 3.16)
project(chip8_emulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

add_executable(chip8
    src/main.cpp
    src/chip8.cpp
    src/platform.cpp
)

target_include_directories(chip8 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(chip8 PRIVATE SDL2::SDL2)