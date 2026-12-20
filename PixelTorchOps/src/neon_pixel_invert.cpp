#include <ATen/ATen.h>
#include <torch/library.h>

#include <arm_neon.h>
#include <cstdint>

at::Tensor neon_invert_pixels_cpu(const at::Tensor& input)
{
    TORCH_CHECK(input.device().is_cpu(), "Expected CPU Tensor");
    TORCH_CHECK(input.scalar_type() == at::kByte, "Expected tensor dtype unit8");
    TORCH_CHECK(input.is_contiguous(), "Expected Contiguous");

    at::Tensor output = at::empty_like(input);

    const auto* src = input.data_ptr<std::uint8_t>();
    auto* dst = output.data_ptr<std::uint8_t>();

    const std::int64_t n = input.numel();
    const uint8x16_t max_v = vdupq_n_u8(255);
    
    std::int64_t i = 0;
    for(; n - i >= 16; i += 16){
        const uint8x16_t pixel_v = vld1q_u8(src + i);
        const uint8x16_t result = vsubq_u8(max_v, pixel_v);

        vst1q_u8(dst + i, result);
    }
    for(; i < n; ++i){
        dst[i] = static_cast<std::uint8_t>(255 - src[i]);
    }

    return output;
}

TORCH_LIBRARY(neon_pixel_ops, m)
{
    m.def("invert(Tensor input) -> Tensor");
}

TORCH_LIBRARY_IMPL(neon_pixel_ops, CPU, m)
{
    m.impl("invert", &neon_invert_pixels_cpu);
}