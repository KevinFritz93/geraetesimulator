cmake_minimum_required(VERSION 3.21)

project(geraetesimulator VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Test)
qt_standard_project_setup(REQUIRES 6.5)

enable_testing()

add_subdirectory(app)

add_subdirectory(core)

add_subdirectory(demo)

add_subdirectory(tests)

