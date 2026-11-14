cmake_minimum_required(VERSION 4.3)
project(FinalProject)

set(CMAKE_CXX_STANDARD 20)

add_executable(FinalProject ijustrenamedit.cpp
        EventManager.cpp
        EventManager.h
        Event.cpp
        Event.h
        AttendeeManagement.cpp
        AttendeeManagement.h
)
