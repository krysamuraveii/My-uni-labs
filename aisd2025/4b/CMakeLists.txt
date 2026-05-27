cmake_minimum_required(VERSION 3.10)
project(SplayTree C)

set(CMAKE_C_STANDART 11)
set(CMAKE_C_STANDART_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(-Wall -Wpedantic -Wextra)

add_executable(splay.out main.c splay.c)
