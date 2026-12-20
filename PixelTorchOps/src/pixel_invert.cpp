#include <torch/library.h>
#include <Aten/Aten.h>

#include <cstdint>

at::Tensor invert_pixels_cpu(const at::Tensor& input)
{
    TORCH_CHECK(input.device().is_cpu(), "Expected CPU Tensor");
    TORCH_CHECK(input.scalar_type() == at::kByte, "Expected tensor of dtype uint8");
    TORCH_CHECK(input.is_contiguous(), "Expected a contiguous tensor");

    at::Tensor output = at::empty_like(input);

    const auto* src = input.data_ptr<std::uint8_t>();
    auto* des = output.data_ptr<std::uint8_t>();

    const std::int64_t n = input.numel();

    for(std::int64_t i = 0; i < n; ++i){
        des[i] = static_cast<std::uint8_t>(255 - src[i]);
    }

    return output;
}

TORCH_LIBRARY(pixel_ops, m)
{
    m.def("invert(Tensor input) -> Tensor");
}

TORCH_LIBRARY_IMPL(pixel_ops, CPU, m)
{
    m.impl("invert", &invert_pixels_cpu);
}