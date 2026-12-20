#include <ATen/ATen.h>
#include <torch/library.h>

#include <cstdint>

at::Tensor stride_handle(const at::Tensor& input)
{
    TORCH_CHECK(input.device().is_cpu());
    TORCH_CHECK(input.scalar_type() == at::kByte);
    TORCH_CHECK(input.dim() == 2);

    const std::int64_t rows = input.size(0);
    const std::int64_t cols = input.size(1);

    const std::int64_t row_strides = input.stride(0);
    const std::int64_t col_strides = input.stride(1);

    at::Tensor output = at::empty(input.sizes(), input.options());

    const auto* src = input.data_ptr<std::uint8_t>();
    auto* dst = output.data_ptr<std::uint8_t>();
    std::int64_t row = 0;
    for(; row < rows; ++row)
    {
        std::int64_t col = 0;
        for(; col < cols; ++col)
        {
            const std::int64_t src_offset = row * row_strides + col * col_strides;
            const std::int64_t dst_offset = row * cols + col;

            dst[dst_offset] = static_cast<std::uint8_t>(255 - src[src_offset]);
        }
    }

    return output;

};

TORCH_LIBRARY(strided_pixel_ops, m)
{
    m.def("invert(Tensor input) -> Tensor");
};

TORCH_LIBRARY_IMPL(strided_pixel_ops, CPU, m)
{
    m.impl("invert", &stride_handle);
};