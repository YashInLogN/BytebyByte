cmake_minimum_required(VERSION 3.20)
project(TestPlayground LANGUAGES CXX)

add_library(salary INTERFACE)

target_include_directories(salary
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(salary INTERFACE cxx_std_20)

add_executable(salary_demo src/main.cpp)

target_link_libraries(salary_demo PRIVATE salary)