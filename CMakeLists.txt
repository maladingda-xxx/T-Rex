cmake_minimum_required(VERSION 3.16)
project(dino_game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

add_executable(dino_game
    src/main.cpp
    src/Dino.cpp
    src/Cactus.cpp
)

target_include_directories(dino_game PRIVATE include ${SDL2_INCLUDE_DIRS})
target_link_libraries(dino_game ${SDL2_LIBRARIES})
