cmake_minimum_required(VERSION 3.16)

project(RouteForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(RouteForge
    src/main.cpp
    src/Router.cpp
    src/NetworkGraph.cpp
    src/BFS.cpp
    src/Dijkstra.cpp
    src/NetworkSimulator.cpp
)

target_include_directories(RouteForge PRIVATE include)