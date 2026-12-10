#include<iostream>
#include<cstddef>

constexpr std::size_t padded_size(std::size_t width, std::size_t alignment)
{
    return ((width + alignment - 1)/ alignment) * alignment;
}

int main()
{
    constexpr std::size_t kWidth = 1919;
    constexpr std::size_t kAlignment = 16;
    static_assert(kAlignment > 0, "Alignment must be positive");
    constexpr std::size_t kPaddedWidth = padded_size(kWidth, kAlignment);
    // static_assert(kPaddedWidth == 1919, "Unexpected padded width");
    std::cout << "K padded width: " << kPaddedWidth << '\n';
    int value;
    std::cout << "Enter the width: ";
    std::cin >> value;
    // constexpr std::size_t paddedWidth = padded_size(value, 16); // error
    const std::size_t paddedWidth = padded_size(value, 16);
    std::cout << "Padded width: " << paddedWidth << '\n';
    return 0;
}