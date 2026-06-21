cmake_minimum_required(VERSION 3.13)

project(codecrafters-shell C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCE_FILES "src/*.c")

add_executable(shell ${SOURCE_FILES}
        src/input.c
        src/input.h)

target_link_libraries(shell PRIVATE readline)