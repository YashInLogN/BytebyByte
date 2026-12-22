#include<ATen/ATen.h>
#include<torch/library.h>

at::Tensor square_cpu(const at::Tensor& input){
    TORCH_CHECK(input.device().is_cpu());
    TORCH_CHECK(input.scalar_type() == at::kFloat || input.scalar_type() == at::kDouble);

    return input * input;
}

TORCH_LIBRARY(square_ops, m){
    m.def("square(Tensor input) -> Tensor");
}

TORCH_LIBRARY_IMPL(square_ops, CPU, m){
    m.impl("square", &square_cpu);
}