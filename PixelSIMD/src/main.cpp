#include "pixel_invert.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

bool check_length(std::size_t n)
{
    std::vector<std::uint8_t> pixels(n);

    for (std::size_t i = 0; i < n; ++i) {
        pixels[i] = static_cast<std::uint8_t>((i * 37) % 256);
    }

    std::vector<std::uint8_t> expected(n);
    for (std::size_t i = 0; i < n; ++i) {
        expected[i] = static_cast<std::uint8_t>(255 - pixels[i]);
    }

    const auto scalar = invert_pixels(pixels);
    const auto neon = neon_invert_pixels(pixels);

    if (scalar != expected || neon != expected) {
        std::cerr << "FAIL: n=" << n << '\n';
        return false;
    }

    std::cout << "PASS: n=" << n << '\n';
    return true;
}

int main()
{
    constexpr std::size_t n = 4'000'003;
    constexpr int repetitions = 50;
    constexpr std::size_t sample_count = 5;

    constexpr std::array<std::size_t, 8> lengths{
        0, 1, 15, 16, 17, 31, 32, 33
    };

    for (const auto length : lengths) {
        if (!check_length(length)) {
            return 1;
        }
    }

    std::vector<std::uint8_t> pixels(n);
    for (std::size_t i = 0; i < n; ++i) {
        pixels[i] = static_cast<std::uint8_t>((i * 37) % 256);
    }

    const auto scalar_check = invert_pixels(pixels);
    const auto neon_check = neon_invert_pixels(pixels);

    if (scalar_check != neon_check) {
        std::cerr << "Scalar and NEON outputs differ\n";
        return 1;
    }

    struct Timing {
        double milliseconds;
        std::uint64_t checksum;
    };

    auto measure = [&](auto function) {
        std::vector<std::uint8_t> output;

        const auto start = std::chrono::steady_clock::now();
        for (int repeat = 0; repeat < repetitions; ++repeat) {
            output = function(pixels);
        }
        const auto stop = std::chrono::steady_clock::now();

        // Consume the final output after timing.
        std::uint64_t checksum = 0;
        for (const auto pixel : output) {
            checksum += pixel;
        }

        const double milliseconds =
            std::chrono::duration<double, std::milli>(stop - start).count();

        return Timing{milliseconds, checksum};
    };

    std::array<double, sample_count> scalar_times{};
    std::array<double, sample_count> neon_times{};

    std::uint64_t expected_checksum = 0;
    for (const auto pixel : scalar_check) {
        expected_checksum += pixel;
    }

    for (std::size_t sample = 0; sample < sample_count; ++sample) {
        Timing scalar{};
        Timing neon{};

        // Alternate order to reduce bias from always timing one first.
        if (sample % 2 == 0) {
            scalar = measure(invert_pixels);
            neon = measure(neon_invert_pixels);
        } else {
            neon = measure(neon_invert_pixels);
            scalar = measure(invert_pixels);
        }

        if (scalar.checksum != expected_checksum ||
            neon.checksum != expected_checksum) {
            std::cerr << "Incorrect benchmark output\n";
            return 1;
        }

        scalar_times[sample] = scalar.milliseconds;
        neon_times[sample] = neon.milliseconds;
    }

    std::sort(scalar_times.begin(), scalar_times.end());
    std::sort(neon_times.begin(), neon_times.end());

    std::cout << "Scalar median: " << scalar_times[sample_count / 2]
              << " ms\n"
              << "NEON median:   " << neon_times[sample_count / 2]
              << " ms\n";

    return 0;
}