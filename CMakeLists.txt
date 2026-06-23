cmake_minimum_required(VERSION 3.10)
project(Raycaster)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(${PROJECT_NAME} main.cpp raycast.cpp game.h game.cpp gamemap.h gamemap.cpp) 

target_link_libraries(${PROJECT_NAME} PRIVATE SFML::Graphics SFML::Window SFML::System) 