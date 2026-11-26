cmake_minimum_required(VERSION 3.20)
project(ayudantia_arbol_b LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ayudantia_arbol_b
    src/main.cpp
    src/Nodo.cpp
    src/ArbolB.cpp
    src/Extensiones.cpp
)
