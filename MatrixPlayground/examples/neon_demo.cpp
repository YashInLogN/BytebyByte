#include<arm_neon.h>
#include<cstdint>
#include<iostream>
#include<span>
#include<stdexcept>
#include<chrono>
#include<vector>



std::int64_t dot_product_neon(
    std::span<const std::int32_t> a,
    std::span<const std::int32_t> b)
{
    if(a.size() != b.size())
    {
        throw std::invalid_argument("Matrices are not equal!!");
    }

    int64x2_t sum01 = vdupq_n_s64(0);
    int64x2_t sum23 = vdupq_n_s64(0);

    std::size_t i = 0;
    for(; a.size() - i >= 4; i += 4)
    {
        const int32x4_t va = vld1q_s32(a.data() + i);
        const int32x4_t vb = vld1q_s32(b.data() + i);

        sum01 = vaddq_s64(
            sum01, vmull_s32(vget_low_s32(va), vget_low_s32(vb)));

        sum23 = vaddq_s64(
            sum23, vmull_s32(vget_high_s32(va), vget_high_s32(vb)));
    }

    std::int64_t sum = vaddvq_s64(sum01) + vaddvq_s64(sum23);

    for(; i < a.size(); ++i){
        sum += static_cast<std::int64_t>(a[i]) * b[i];
    }

    return sum;
};

void check_case(
    const std::vector<std::int32_t>& a,
    const std::vector<std::int32_t>& b,
    std::int64_t expected)
{
    const auto actual = dot_product_neon(a, b);

    std::cout << "n=" << a.size()
              << " result=" << actual
              << " expected=" << expected
              << (actual == expected ? " PASS\n" : " FAIL\n");
};



int main()
{
    constexpr std::size_t n = 1'000'000;
    constexpr int repetitions = 100;

    std::vector<std::int32_t> a(n, 2);
    std::vector<std::int32_t> b(n, 3);
    const std::int64_t expected = static_cast<std::int64_t>(n) * 6;

    const auto warmup_result = dot_product_neon(a, b);
    if (warmup_result != expected) {
        std::cerr << "Incorrect result\n";
        return 1;
    }

    std::int64_t checksum = 0;
    const auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < repetitions; ++i) {
        checksum += dot_product_neon(a, b);
    }

    const auto stop = std::chrono::steady_clock::now();
    const double elapsed =
        std::chrono::duration<double, std::milli>(stop - start).count();

    if (checksum != expected * repetitions) {
        std::cerr << "Incorrect checksum\n";
        return 1;
    }

    std::cout << "NEON result: " << warmup_result << '\n'
              << "NEON elapsed: " << elapsed << " ms\n";
}