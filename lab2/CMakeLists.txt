cmake_minimum_required(VERSION 3.16)
project(Lab2Variant15 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab2_part1
    part1/main.cpp
    part1/methods/sign.cpp
    part1/methods/sign_list.cpp
)
target_include_directories(lab2_part1 PRIVATE part1)

add_executable(lab2_part2
    part2/main.cpp
    part2/methods/text_processor.cpp
)
target_include_directories(lab2_part2 PRIVATE part2)
