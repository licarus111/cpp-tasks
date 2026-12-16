cmake_minimum_required(VERSION 4.3)
project(Saper)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(Saper main.cpp
        Board.cpp
        Board.hpp)
