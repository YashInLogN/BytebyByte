#include<stdexcept>
#include<span>
#include<cstdint>
#include<iostream>
#include<vector>
#include<chrono>

std::int64_t dot_product(
    std::span<const std::int32_t> a,
    std::span<const std::int32_t> b)
{
    if(a.size() != b.size()){
        throw std::invalid_argument("Matrices size are not equal!!");
    }

    std::int64_t sum = 0;
    for(std::size_t i = 0; i < a.size(); ++i)
    {
        sum += static_cast<std::int64_t>(a[i]) * b[i];
    }

    return sum;
};

int main()
{
    constexpr std::size_t n = 1'000'000;
    constexpr int repetitions = 100;

    std::vector<std::int32_t> a(n, 2);
    std::vector<std::int32_t> b(n, 3);

    // Expected: n elements, each contributing 2 * 3.
    const std::int64_t expected = static_cast<std::int64_t>(n) * 6;

    // Warm up before timing.
    const auto warmup_result = dot_product(a, b);

    std::int64_t checksum = 0;
    const auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < repetitions; ++i) {
        checksum += dot_product(a, b);
    }

    const auto stop = std::chrono::steady_clock::now();
    const auto elapsed =
        std::chrono::duration<double, std::milli>(stop - start).count();

    if (warmup_result != expected || checksum != expected * repetitions) {
        std::cerr << "Incorrect result\n";
        return 1;
    }

    std::cout << "Result: " << warmup_result << '\n'
              << "Elapsed: " << elapsed << " ms\n";
}