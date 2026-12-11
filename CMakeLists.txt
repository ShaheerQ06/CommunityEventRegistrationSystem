# Lower minimum version for CLion - Zawad
cmake_minimum_required(VERSION 3.20)
project(FinalProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(FinalProject Main.cpp
        EventManager.cpp
        EventManager.h
        Organization.cpp
        Organization.h
        Attendee.cpp
        Attendee.h
        Event.h
        Event.cpp
        Money.cpp
        Money.h
        DataIO.cpp
        DataIO.h
)
