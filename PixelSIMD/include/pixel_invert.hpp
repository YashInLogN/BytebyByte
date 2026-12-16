#pragma once

#include<cstdint>
#include<span>
#include<vector>

std::vector<std::uint8_t> invert_pixels(
    std::span<const std::uint8_t> pixels);

std::vector<std::uint8_t> neon_invert_pixels(
    std::span<const std::uint8_t> pixels);