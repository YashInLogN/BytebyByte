#include<iostream>
#include<type_traits>

template <typename Pixel>
using Accumulator = std::conditional_t<
    std::is_integral_v<Pixel>,
    long long,
    double
>;

int main()
{
    Accumulator<unsigned char> pixel_sum = 0; //long long
    Accumulator<float> float_sum = 0; //double
    return 0;
}