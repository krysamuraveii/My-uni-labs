cmake_minimum_required(VERSION 3.10)
project(User CXX)

set(CMAKE_CXX_STANDART 17)
set(CMAKE_CXX_STANDART_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wpedantic -Wextra)

add_executable(program main.cpp user.cpp)
