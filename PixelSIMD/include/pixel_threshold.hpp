#pragma once

#include<vector>
#include<cstdint>
#include<span>
#include<cstddef>

std::vector<std::uint8_t> pixel_threshold(
    std::span<const std::uint8_t> pixels,
    std::uint8_t threshold);

std::vector<std::uint8_t> neon_pixel_threshold(
    std::span<const std::uint8_t> pixels,
    std::uint8_t threshold);