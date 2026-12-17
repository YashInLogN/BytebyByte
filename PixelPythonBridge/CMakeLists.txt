cmake_minimum_required(VERSION 3.20)

project(PixelPythonBridge LANGUAGES CXX)

find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)

execute_process(
    COMMAND "${Python_EXECUTABLE}" -m pybind11 --cmakedir
    OUTPUT_VARIABLE pybind11_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY
)

find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(pixel_bridge
    src/binding.cpp 
    src/pixel_invert.cpp
)

target_include_directories(pixel_bridge PRIVATE include)
target_compile_features(pixel_bridge PRIVATE cxx_std_20)