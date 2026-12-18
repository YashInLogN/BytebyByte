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

# pybind11_add_module(pixel_bridge // pixel_inversion
#     src/binding.cpp 
#     src/pixel_invert.cpp
# )

# target_include_directories(pixel_bridge PRIVATE include)
# target_compile_features(pixel_bridge PRIVATE cxx_std_20)

# pybind11_add_module(flatten_threshold //flat_threshold
#     src/flat_threshold.cpp 
#     src/flat_binding.cpp
# )

# target_include_directories(flatten_threshold PRIVATE include)
# target_compile_features(flatten_threshold PRIVATE cxx_std_20)

pybind11_add_module(grayscale_image 
    src/image_binding.cpp 
    src/neon_image.cpp 
)

target_include_directories(grayscale_image PRIVATE include)
target_compile_features(grayscale_image PRIVATE cxx_std_20)

target_compile_options(grayscale_image PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic 
)

option(ENABLE_SANITIZERS "ASan and UBSan compiler debugging is off" OFF)

if(ENABLE_SANITIZERS)
    message(STATUS "C++ compiler id: '${CMAKE_CXX_COMPILER_ID}'")
    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang"
       OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang"
       OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        
       target_compile_options(grayscale_image PRIVATE 
            -fsanitize=address,undefined
            -fno-omit-frame-pointer )

        target_link_options(grayscale_image PRIVATE 
            -fsanitize=address,undefined )

    else()
        message(FATAL_ERROR "Unsupported compiler for ASan and UBSan: '${CMAKE_CXX_COMPILER_ID}'")
    endif()
endif()