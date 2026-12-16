#include "pixel_invert.hpp"

#include<vector>
#include<cstdint>
#include<iostream>

int main()
{
    const std::vector<std::uint8_t> pixels{1, 2, 3, 4, 0};
    const auto inverted = neon_invert_pixels(pixels);

    for(const auto pixel: inverted){
        std::cout << static_cast<unsigned int>(pixel) << " ";
    }
    std::cout << '\n';
    return 0;
}