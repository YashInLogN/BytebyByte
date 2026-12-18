#include "image.hpp"

#include<pybind11/pybind11.h>
#include<pybind11/numpy.h>

#include<cstdint>
#include<cstddef>

namespace py = pybind11;

py::array_t<std::uint8_t> image_from_python(
    py::array input,
    int threshold
)
{
    if(!input.dtype().is(py::dtype::of<std::uint8_t>())){
        throw py::type_error("Expected a numpy array f type uint8");
    }

    if(threshold < 0 || threshold > 255){
        throw py::value_error("Threshold must be in 8 bit unsigned int range.");
    }

    const py::buffer_info info = input.request();

    const std::size_t height = static_cast<std::size_t>(info.shape[0]);
    const std::size_t width = static_cast<std::size_t>(info.shape[1]);

    if(info.ndim != 2){
        throw py::value_error("Array expected to be 2D");
    }

    if(width == 0 || height == 0){
        return py::array_t<std::uint8_t>(
            {info.shape[0], info.shape[1]});
    }

    if (info.strides[1] != 1 || info.strides[0] < 0) {
        throw py::value_error(
            "Expected adjacent columns and a non-negative row stride");
    }

    const std::size_t stride_bytes = static_cast<std::size_t>(info.strides[0]);


    if(stride_bytes < width){
        throw py::value_error("Stride byte are too small");
    }

    const std::size_t last_row = height - 1;
    const std::size_t max_size = std::numeric_limits<std::size_t>::max();

    if(last_row > (max_size - width)/ stride_bytes || width > max_size/height){
        throw py::value_error("Image dimensions are too large");
    }

    const std::size_t input_size = last_row * stride_bytes + width;

    const auto* data = static_cast<const std::uint8_t*>(info.ptr);

    const std::span<const std::uint8_t> pixels(data, input_size);

    const GrayScaleImage image{
        pixels,
        width,
        height,
        stride_bytes
    };

    const auto result = neon_image(image, static_cast<std::uint8_t>(threshold));

    py::array_t<std::uint8_t> output({info.shape[0], info.shape[1]});

    std::copy(result.begin(), result.end(), output.mutable_data());

    return output;

}

PYBIND11_MODULE(grayscale_image, module)
{
    module.doc() = "Grayscale image thresholding";
    module.def("threshold_image", &image_from_python,
               "Threshold a 2D uint8 grayscale image");
}