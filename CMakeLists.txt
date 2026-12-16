cmake_minimum_required(VERSION 3.10.0)
project(ma)

set(CMAKE_CXX_STANDARD 17)

add_executable(ma src/main.cpp)

target_include_directories(ma PRIVATE external/)