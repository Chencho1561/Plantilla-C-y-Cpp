cmake_minimum_required(VERSION 3.15)
project(PlantillaFisica LANGUAGES CXX)

add_executable(simulacion main.cpp)
set_target_properties(simulacion PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
