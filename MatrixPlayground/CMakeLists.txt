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

add_executable(matrix_copy_tests tests/matrix_copy_tests.cpp)
target_link_libraries(matrix_copy_tests PRIVATE matrix)

add_executable(matrix_move_tests tests/matrix_move_tests.cpp)
target_link_libraries(matrix_move_tests PRIVATE matrix)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
        target_compile_options(matrix_demo PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(matrix_demo PRIVATE
            -fsanitize=address,undefined
        )

    else()
        message(FATAL_ERROR "Sanitizers are not configured for this compiler")
    endif()
endif()