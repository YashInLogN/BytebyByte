#include<iostream>
#include<vector>
#include<span>
#include<cstdint>
#include<cstddef>
#include<optional>
#include<algorithm>


std::optional<std::uint8_t> largest_pixel(std::span<const std::uint8_t> pixels)
{
    if(pixels.empty())
    {
        return std::nullopt;
    }

    auto max = pixels.front();

    for(std::uint8_t pixel: pixels)
    {
        if(pixel > max) max = pixel;
    }

    return max;
}

std::optional<std::size_t> biggest_pixel(std::span<const std::uint8_t> pixels)
{
    if(pixels.empty()) return std::nullopt;

    const auto max = std::max_element(pixels.begin(), pixels.end());

    return static_cast<std::size_t>(*max);
}

int main()
{
    std::vector<std::uint8_t> dynamic_pixels{10, 20, 30, 100, 0};
    if(auto max = biggest_pixel(dynamic_pixels))
    {
        std::cout << "Largest: " << *max << '\n';
    }else
    {
        std::cout << "Nothing to inspect" << '\n';
    }

    return 0;
}