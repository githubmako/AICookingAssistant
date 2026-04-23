cmake_minimum_required(VERSION 3.16)

project(AI_Cookbook VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network Charts)

qt_standard_project_setup()

qt_add_executable(AI_Cookbook
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(AI_Cookbook PRIVATE
    Qt6::Widgets
    Qt6::Network
    Qt6::Charts
)