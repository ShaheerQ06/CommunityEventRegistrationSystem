# Include every implementation file and use a CLion-compatible CMake version.
cmake_minimum_required(VERSION 3.20)
project(FinalProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(FinalProject
    Main.cpp
    Attendee.cpp
    AttendeeManager.cpp
    Event.cpp
    EventManager.cpp
    Organization.cpp
    Registration.cpp
    RegistrationManager.cpp
    FileManager.cpp
)
