cmake_minimum_required(VERSION 4.3)
project(Saper)

set(CMAKE_CXX_STANDARD 20)

add_executable(Saper main.cpp
        Board.cpp
        Board.hpp)
