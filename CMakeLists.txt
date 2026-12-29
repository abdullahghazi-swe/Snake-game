cmake_minimum_required(VERSION 4.0)

project(snake)

add_executable(snake 
    src/main.cpp
    src/input.cpp
    src/snake.cpp
    src/render.cpp
)

target_include_directories(snake PRIVATE include)