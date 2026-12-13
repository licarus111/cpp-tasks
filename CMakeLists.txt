cmake_minimum_required(VERSION 4.3)
project(StudyFlow)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(StudyFlow project/main.cpp
        project/domain/Event.cpp
        project/domain/Event.hpp
        project/domain/EventTypes.cpp
        project/domain/EventTypes.hpp
        project/logic/Repository.hpp
        project/logic/Algorithms.hpp
        project/logic/Planner.cpp
        project/logic/Planner.hpp
        project/storage/IStorage.hpp
        project/storage/FileStorage.cpp
        project/storage/FileStorage.hpp
        project/ui/ConsoleUI.cpp
        project/ui/ConsoleUI.hpp
        project/date_time/Date.cpp
        project/date_time/Date.hpp
        project/date_time/Time.cpp
        project/date_time/Time.hpp
        project/domain/Teacher.cpp
        project/domain/Teacher.hpp
        project/domain/Subject.cpp
        project/domain/Subject.hpp
)
