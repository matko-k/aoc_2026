
cmake_minimum_required(VERSION 3.20)

project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB DAYS CONFIGURE_DEPENDS "day*.cpp")

foreach(DAY_FILE ${DAYS})
    get_filename_component(DAY_NAME ${DAY_FILE} NAME_WE)

    add_executable(${DAY_NAME} ${DAY_FILE})
endforeach()
