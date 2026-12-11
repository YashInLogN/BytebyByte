#include<iostream>
#include<cstdint>
#include<vector>
#include<algorithm>
#include<optional>
#include<span>

std::optional<std::size_t> found(std::span<const std::uint8_t> pixels, std::uint8_t e)
{
    if(pixels.empty()) return std::nullopt;

    const auto element = std::find_if(
        pixels.begin(), pixels.end(),
        [e](std::uint8_t pixel)
        {
            return pixel >= e;
        });

    if(element == pixels.end()) return std::nullopt;

    return static_cast<std::size_t>(*element);
}

int main()
{
    std::vector<uint8_t> pixels{200, 255, 250, 100, 10};
    int threshold;
    std::cout << "Enter the value of threshold(0- 255): ";
    if(!(std::cin >> threshold) || threshold > 255 || threshold < 0)
    {
        std::cout << "Invalid threshold" << '\n';
        return 1;
    }
    if(auto count = found(pixels, threshold))
        std::cout << *count << '\n';
    else{
        std::cout << "No match." << '\n';
    }
    return 0;
}

