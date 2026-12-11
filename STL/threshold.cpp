#include<iostream>
#include<algorithm>
#include<span>
#include<vector>
#include<array>
#include<cstddef>
#include<optional>

std::optional<std::size_t> threshold(std::span<const std::uint8_t> pixels, std::size_t t)
{   
    if(pixels.empty())
    {
        return std::nullopt;
    }
    const auto saturated_count = std::count_if(
        pixels.begin(),
        pixels.end(),
        [t](std::uint8_t pixel)
        {
            return pixel >= t;
        }
    );

    return static_cast<std::size_t>(saturated_count);
};


int main()
{
    int pixel;
    std::cout << "Enter the threshold value(0 - 255): ";
    if(!(std::cin >> pixel) || pixel > 255 || pixel < 0)
    {
        std::cout << "Invalid" << '\n';
        return 1;
    }
    std::vector<std::uint8_t> dynamic_pixels{10, 200, 250, 30, 255};
    if(auto value = threshold(dynamic_pixels, pixel))
    {
        std::cout << "Saturated pixel count: " << *value << '\n';
    }
    else
    {
        std::cout << "Nothing to inspect." << '\n';
    }
    return 0;
}