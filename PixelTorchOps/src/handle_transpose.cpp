#include <ATen/ATen.h>
#include <torch/library.h>


#include <cstdint>

at::Tensor handle_transpose_tensor(const at::Tensor& input)
{
    TORCH_CHECK(input.device().is_cpu(), "Expected CPU tensor");
    TORCH_CHECK(input.scalar_type() == at::kByte, "Expected tensor uint8 dtype");
    TORCH_CHECK(input.dim() == 2);
    //TORCH_CHECK(input.is_contiguous(), "Expected contiguous tensor");

    const at::Tensor contiguous_input = input.contiguous();

    at::Tensor output = at::empty_like(contiguous_input);

    const auto* src = contiguous_input.data_ptr<std::uint8_t>();
    auto* dst = output.data_ptr<std::uint8_t>();
    
    const std::int64_t n = contiguous_input.numel();
    std::int64_t i = 0;
    for(; i < n; ++i){
        dst[i] = static_cast<std::uint8_t>(255 - src[i]);
    }

    return output;

};

TORCH_LIBRARY(pixel_ops, m)
{
    m.def("invert(Tensor input) -> Tensor");
};

TORCH_LIBRARY_IMPL(pixel_ops, CPU, m)
{
    m.impl("invert", &handle_transpose_tensor);
};