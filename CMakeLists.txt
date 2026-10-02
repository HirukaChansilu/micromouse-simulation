cmake_minimum_required(VERSION 3.10)

project(MicroMouseSimulation)

find_package(SDL3 CONFIG REQUIRED)

add_executable(MicroMouseSimulation main.cpp)

target_link_libraries(MicroMouseSimulation PRIVATE SDL3::SDL3)