#include "pixel_invert.hpp"

std::vector<std::uint8_t> pixel_invert(
    std::span<const std::uint8_t> pixels)
{
    std::vector<std::uint8_t> output(pixels.size());

    std::size_t i = 0;
    for(; i < pixels.size(); ++i){
        output[i] = static_cast<std::uint8_t>(255 - pixels[i]);
    }

    return output;
}