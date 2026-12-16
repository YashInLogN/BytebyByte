#include<arm_neon.h>
#include<cstddef>
#include<cstdint>
#include "pixel_invert.hpp"

std::vector<std::uint8_t> neon_invert_pixels(
    std::span<const std::uint8_t> pixels)
{
    // uint8x16_t pixel_lane = vld1q_u8(pixels);
    uint8x16_t max_v = vdupq_n_u8(255);

    // uint8x16_t inverted = vsubq_u8(max_v, pixel_lane);

    std::vector<std::uint8_t> output(pixels.size());

    std::size_t i = 0;
    for(; pixels.size() - i >= 16; i += 16)
    {
        uint8x16_t pixel_lane = vld1q_u8(pixels.data() + i);

        uint8x16_t inverted = vsubq_u8(max_v, pixel_lane);

        vst1q_u8(output.data() + i, inverted);

    }


    for(; i < pixels.size(); ++i)
    {
        output[i] = static_cast<uint8_t>(255 - pixels[i]);
    }

    return output;
}