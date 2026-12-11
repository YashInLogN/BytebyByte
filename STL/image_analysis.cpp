#include<iostream>
#include<vector>
#include<cstddef>
#include<cstdint>
#include<span>
#include<optional>
#include<algorithm>
#include<iterator>

struct ImageStats {
    std::uint8_t minimum;
    std::uint8_t maximum;
    std::size_t pixels_at_or_above_threshold;
};


std::optional<ImageStats> image_analysis(std::span<const std::uint8_t> pixels, std::size_t threshold)
{
    if(pixels.empty()) return std::nullopt;
    const auto max = std::max_element(pixels.begin(), pixels.end());
    const auto min = std::min_element(pixels.begin(), pixels.end());
    const auto separated_count = std::count_if(
        pixels.begin(), pixels.end(),
        [threshold](std::uint8_t pixel)
        {
            return pixel >= threshold;
        });

    ImageStats image;
    image.minimum = *min;
    image.maximum = *max;
    image.pixels_at_or_above_threshold = static_cast<std::size_t>(separated_count);

    return image;
};

std::vector<uint8_t> invert(std::span<const std::uint8_t> pixels)
{
    std::vector<uint8_t> inverted;
    inverted.reserve(pixels.size());

    std::transform(
        pixels.begin(), pixels.end(),
        std::back_inserter(inverted),
        [](std::uint8_t pixel)
        {
            return static_cast<uint8_t>(255 - pixel);
        });

    return inverted;
}

int main()
{
    std::vector<uint8_t> pixels{10, 200, 250, 240, 100};
    int threshold;
    std::cout << "Enter the threshold value(0 - 255): ";
    if(!(std::cin >> threshold) || threshold < 0 || threshold > 255)
    {
        std::cout << "Invalid threshold value." << '\n';
        return 1;
    }
    if(const auto stats = image_analysis(pixels, static_cast<std::size_t>(threshold)))
    {
        std::cout << "Minimum: " << static_cast<unsigned>(stats->minimum) << '\n';
        std::cout << "Maximum: " << static_cast<unsigned>(stats->maximum) << '\n';
        std::cout << "Pixels_at_or_above_threshold: " << stats->pixels_at_or_above_threshold << '\n';
    }
    else
    {
        std::cout << "Nothing to analyse." << '\n';
    }
    std::vector<std::uint8_t> inverted_pixels = invert(pixels);
    for(std::uint8_t pixel: inverted_pixels)
    {
        std::cout << static_cast<unsigned int>(pixel) << ", ";
    }std::cout << '\n';
    return 0;
};