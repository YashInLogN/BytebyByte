#include "flat_threshold.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include <cstddef>

namespace py = pybind11;

py::array_t<std::uint8_t> threshold_from_python(
    py::array_t<std::uint8_t, py::array::c_style> input,
    int threshold)
{
    const py::buffer_info info = input.request();

    if(threshold < 0 || threshold > 255) {
        throw py::value_error("Threshold value must be between 0 and 255");
    }

    if(info.ndim != 1){
        throw py::value_error("Expected a one-dimensional array");
    }

    const auto* data = static_cast<const std::uint8_t*>(info.ptr);

    const std::span<const std::uint8_t> pixels(
        data, static_cast<std::size_t>(info.size));

    const auto result = flat_threshold(pixels, static_cast<std::uint8_t>(threshold));

    py::array_t<std::uint8_t> output(static_cast<std::size_t>(info.size));

    std::copy(result.begin(), result.end(), output.mutable_data());

    return output;
    
}

PYBIND11_MODULE(flatten_threshold, module)
{
    module.doc() = "C++ pixels processing examples";
    module.def("flat_threshold", &threshold_from_python,
                "Threshold flattening of 1d uint 8 type array");
};
