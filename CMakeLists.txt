cmake_minimum_required(VERSION 3.10)

project(MicroMouseSimulation)

find_package(SDL3 CONFIG REQUIRED)

add_executable(MicroMouseSimulation 
    src/main.cpp
    src/app/app.cpp
    src/cell/cell.cpp
    src/maze/maze.cpp
    src/mouse/mouse.cpp)

target_link_libraries(MicroMouseSimulation PRIVATE SDL3::SDL3)

target_include_directories(MicroMouseSimulation PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)