#include "pixel_invert.hpp"

#include<cstddef>


std::vector<std::uint8_t> invert_pixels(
    std::span<const std::uint8_t> pixels)
{

    std::vector<std::uint8_t> inverted_pixels(pixels.size());

    std::size_t i = 0;
    for(; i < pixels.size(); ++i){
        inverted_pixels[i] = static_cast<uint8_t>(255 - pixels[i]);
    }

    return inverted_pixels;
};
