cmake_minimum_required(VERSION 3.5)

project(VoleMachine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ALU.cpp
    ALU.h
    CPU.cpp
    CPU.h
    CU.cpp
    CU.h
    Memory.cpp
    Memory.h
    Register.h
    Register.cpp
    Machine.cpp
    Machine.h
)

add_executable(VoleMachine ${PROJECT_SOURCES})

target_link_libraries(VoleMachine PRIVATE Qt6::Widgets)