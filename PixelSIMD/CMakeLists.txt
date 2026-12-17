cmake_minimum_required(VERSION 3.20)

project(PixelSIMD LANGUAGES CXX)


# add_executable(pixel_simd # pixel_inversion
#     src/main.cpp 
#     src/pixel_invert.cpp
#     src/neon_pixel_invert.cpp 
# )

# add_executable(pixel_simd # flat_thresholding
#     src/main_.cpp 
#     src/pixel_threshold.cpp 
#     src/neon_pixel_threshold.cpp
# )

add_executable(pixel_simd # padded GrayScale-Image
    src/_main_.cpp 
    src/threshold_image.cpp 
    src/neon_threshold_image.cpp
)

target_compile_features(pixel_simd PRIVATE cxx_std_20)

target_include_directories(pixel_simd
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_options(pixel_simd PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

option(ENABLE_SANITIZERS "ASan and UBSan are turned off" OFF)

if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
        target_compile_options(pixel_simd PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(pixel_simd PRIVATE
            -fsanitize=address,undefined
        )
    else()
        message("Compiler is not configured for Sanitizers")
    endif()
endif()