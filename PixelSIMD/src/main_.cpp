#include "pixel_threshold.hpp"
#include<vector>
#include<iostream>
#include<cstdint>


int main()
{
    std::vector<std::uint8_t> pixels{10, 20, 30, 90, 150, 200};
    for(const auto pixel: pixels){
        std::cout << static_cast<unsigned>(pixel) << " ";
    }
    std::cout << '\n';

    std::vector<std::uint8_t> result = pixel_threshold(pixels, static_cast<std::uint8_t>(100));

    for(const auto pixel: result){
        std::cout << static_cast<unsigned>(pixel) << " ";
    }
    std::cout << '\n';
    return 0;
}