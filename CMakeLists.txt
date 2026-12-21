cmake_minimum_required(VERSION 3.16)
project(aed_email_eu_core)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(email_graphs
    src/main.cpp
    src/Graph.cpp
    src/Graph.hpp
)
