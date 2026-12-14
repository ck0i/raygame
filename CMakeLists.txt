cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Ensure ninja is being used
if (NOT CMAKE_GENERATOR STREQUAL "Ninja Multi-Config")
    message(FATAL_ERROR "Please use Ninja Multi-Config generator")
endif ()

option(RAYGAME_BUILD_EXAMPLES "Builds raygames examples" OFF)

project(RayGame)

add_subdirectory(raygame)

if (RAYGAME_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif ()