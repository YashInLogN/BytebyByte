#include "flat_threshold.hpp"

#include<cstdint>

std::vector<std::uint8_t> flat_threshold(
    std::span<const std::uint8_t> pixels,
    std::uint8_t threshold)
{
    std::vector<std::uint8_t> output(pixels.size());

    std::size_t i = 0;
    for(; i < pixels.size(); ++i){
        output[i] = pixels[i] >= threshold ? 255 : 0;
    }

    return output;
}