#include "flat_threshold.hpp"

#include<arm_neon.h>

std::vector<std::uint8_t> neon_flat_threshold(
    std::span<const std::uint8_t> pixels,
    std::uint8_t threshold)
{

    uint8x16_t threshold_v = vdupq_n_u8(threshold);
    uint8x16_t max_v = vdupq_n_u8(255);
    uint8x16_t min_v = vdupq_n_u8(0);
    std::vector<std::uint8_t> output(pixels.size());

    std::size_t i = 0;
    for(; pixels.size() - i >= 16; i += 16){
        uint8x16_t pixel_v = vld1q_u8(pixels.data() + i);

        uint8x16_t mask = vcgeq_u8(pixel_v, threshold_v);
        uint8x16_t result = vbslq_u8(mask, max_v, min_v);

        vst1q_u8(output.data() + i, result);
    }

    return output;

}