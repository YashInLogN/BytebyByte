cmake_minimum_required(VERSION 3.20)
project(MatrixPlayground LANGUAGES CXX)

add_library(matrix INTERFACE)

target_include_directories(matrix
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(matrix INTERFACE cxx_std_20)

add_executable(matrix_demo src/main.cpp)
target_link_libraries(matrix_demo PRIVATE matrix)