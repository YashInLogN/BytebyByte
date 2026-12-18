#pragma once

#include<cstdint>
#include<vector>
#include<span>

std::vector<std::uint8_t> pixel_invert(
    std::span<const std::uint8_t> pixels);

std::vector<std::uint8_t> neon_pixel_invert(
    std::span<const std::uint8_t> pixels);