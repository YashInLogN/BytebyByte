#include<iostream>
#include<vector>
#include<cstdint>
#include<algorithm>
#include<iterator>

int main()
{
    std::vector<uint8_t> dynamic_pixels{10, 20, 30, 40, 0};
    std::vector<uint8_t> inverted;
    inverted.reserve(dynamic_pixels.size());

    std::transform(
        dynamic_pixels.begin(),
        dynamic_pixels.end(),
        std::back_inserter(inverted),
        [](std::uint8_t pixel)
        {
            return static_cast<uint8_t>(255 - pixel);
        });

    for(std::uint8_t pixel: inverted)
    {
        std::cout << static_cast<unsigned int>(pixel) << ", ";
    }
    std::cout << '\n';
    return 0;
}