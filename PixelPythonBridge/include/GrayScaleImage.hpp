#include<span>
#include<cstddef>
#include<cstdint>

struct GrayScaleImage{
    std::span<const std::uint8_t> pixels;
    std::size_t width;
    std::size_t height;
    std::size_t stride_bytes;
};