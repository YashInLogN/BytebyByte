#include<iostream>
#include<array>
#include<span>
#include<cstdint>
#include<vector>


std::uint64_t sum_pixels(std::span<const std::uint8_t> pixels)
{
    std::uint64_t sum = 0;

    for(std::uint8_t pixel: pixels)
    {
        sum += pixel;
    }

    return sum;
};


int main()
{
    std::array<std::uint8_t, 4> fixed_pixels{10, 20, 30, 40};
    std::vector<std::uint8_t> dynamic_pixels{10, 20, 30};
    
    std::cout << sum_pixels(fixed_pixels) << '\n';
    std::cout << sum_pixels(dynamic_pixels) << '\n';
    return 0;
}