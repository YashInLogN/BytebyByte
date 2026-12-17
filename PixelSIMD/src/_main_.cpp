#include "threshold_gray_image_view.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

int main()
{
    constexpr std::size_t width = 19;
    constexpr std::size_t height = 2;
    constexpr std::size_t stride = 24;
    constexpr std::uint8_t threshold = 128;

    // Fill padding with 250 deliberately. Padding must not be processed.
    std::vector<std::uint8_t> storage(height * stride, 250);

    const std::array<std::uint8_t, width> row0{
        0, 127, 128, 255, 10, 200, 127, 129, 1, 128,
        42, 255, 126, 130, 99, 100, 101, 102, 250
    };

    const std::array<std::uint8_t, width> row1{
        255, 0, 127, 128, 129, 126, 200, 10, 100, 150,
        127, 128, 1, 2, 3, 4, 5, 6, 7
    };

    for (std::size_t col = 0; col < width; ++col) {
        storage[col] = row0[col];
        storage[stride + col] = row1[col];
    }

    GrayImageView image{storage, width, height, stride};

    const std::array<std::uint8_t, width * height> expected{
        // Row 0: pixel >= 128 becomes 255; otherwise 0
        0, 0, 255, 255, 0, 255, 0, 255, 0, 255,
        0, 255, 0, 255, 0, 0, 0, 0, 255,

        // Row 1
        255, 0, 0, 255, 255, 0, 255, 0, 0, 255,
        0, 255, 0, 0, 0, 0, 0, 0, 0
    };

    const auto scalar = pixel_threshold_view(image, threshold);
    const auto neon = neon_pixel_threshold_view(image, threshold);

    const bool scalar_ok =
        scalar.size() == expected.size() &&
        std::equal(scalar.begin(), scalar.end(), expected.begin());

    const bool neon_ok =
        neon.size() == expected.size() &&
        std::equal(neon.begin(), neon.end(), expected.begin());

    std::cout << "Scalar matches expected: " << std::boolalpha << scalar_ok << '\n';
    std::cout << "NEON matches expected:   " << std::boolalpha << neon_ok << '\n';

    if (!scalar_ok || !neon_ok) {
        std::cerr << "Threshold test failed\n";
        return 1;
    }

    std::cout << "Both implementations passed\n";
    return 0;
}