cmake_minimum_required(VERSION 4.3)
project(FinalProject)

set(CMAKE_CXX_STANDARD 20)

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
        Money.h)