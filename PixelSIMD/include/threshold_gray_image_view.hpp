#include "gray_image_view.hpp"

std::vector<std::uint8_t> pixel_threshold_view(
    GrayImageView image,
    std::uint8_t threshold);

std::vector<std::uint8_t> neon_pixel_threshold_view(
    GrayImageView image,
    std::uint8_t threshold);