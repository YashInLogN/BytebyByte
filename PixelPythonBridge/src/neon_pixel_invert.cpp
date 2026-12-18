#include "pixel_invert.hpp"

#include <arm_neon.h>

std::vector<std::uint8_t> neon_pixel_invert(
    std::span<const std::uint8_t> pixels)
{
    uint8x16_t max_v = vdupq_n_u8(255);
    std::vector<std::uint8_t> output(pixels.size());

    std::size_t i = 0;
    for(; pixels.size() - i >= 16; i += 16)
    {
        uint8x16_t pixel_v = vld1q_u8(pixels.data() + i);

        uint8x16 result = vsubq_u8(max_v, pixel_v);

        vst1q_u8(output.data() + i, result);
    }

    return output;
}