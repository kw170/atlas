cmake_minimum_required(VERSION 3.20)

project(AtlasSimulation)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(atlas_sim
    src/main.cpp
    src/world.cpp
    src/robot.cpp
    src/maps.cpp
    src/pathfinder.cpp
)

target_include_directories(atlas_sim PRIVATE include)