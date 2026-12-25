cmake_minimum_required(VERSION 3.29)
project(maze_generator)

set(CMAKE_CXX_STANDARD 20)

add_executable(maze_generator
        src/main.cpp
        src/maze.cpp
)
add_executable(checker
        tests/checker.cpp
)
