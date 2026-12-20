#pragma once

#include<vector>
#include<span>
#include<cstdint>

std::vector<std::uint8_t> flat_threshold(
    std::span<const std::uint8_t> pixels,
    std::uint8_t threshold);

// std::vector<std::uint8_t> neon_flat_threshold(
//     std::span<const std::uint8_t> pixels,
//     std::uint8_t threshold);