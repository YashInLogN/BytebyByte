cmake_minimum_required(VERSION 3.20)
project(MatrixPlayground LANGUAGES CXX)

add_executable(matrix_demo matrix.cpp)
target_compile_features(matrix_demo PRIVATE cxx_std_20)