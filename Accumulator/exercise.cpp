#include<iostream>
#include<type_traits>

template <typename Pixel>
using Accumulator = std::conditional_t<
    std::is_integral_v<Pixel>,
    long long,
    double
>;

template <typename Pixel>
Accumulator<Pixel> accumulate(Pixel value)
{
    static_assert(std::is_arithmetic_v<Pixel>, "Pixel must be a numeric type");
    return value;
};

int main()
{
    auto integer_result = accumulate(static_cast<unsigned char>(42));
    auto floating_result = accumulate(2.5f);

    static_assert(std::is_same_v<decltype(integer_result), long long>);
    static_assert(std::is_same_v<decltype(floating_result), double>);

    std::cout << integer_result << '\n';
    std::cout << floating_result << '\n';

    return 0;
}