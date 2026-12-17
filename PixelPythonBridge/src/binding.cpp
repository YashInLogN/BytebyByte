#include <pixel_invert.hpp>

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>

#include <span>
#include <cstdint>

namespace py = pybind11;

py::array_t<std::uint8_t> invert_from_python(
    py::array_t<std::uint8_t, py::array::c_style> input)
{
    const py::buffer_info info = input.request();

    if(info.ndim != 1)
    {
        throw py::value_error("Expected a one-dimensional array");
    }

    const auto* data = static_cast<const std::uint8_t*>(info.ptr);

    const std::span<const std::uint8_t> pixels(
        data, static_cast<std::size_t>(info.size));

    const auto result = pixel_invert(pixels);
    
    py::array_t<std::uint8_t> output(static_cast<std::size_t>(info.size));

    std::copy(result.begin(), result.end(), output.mutable_data());

    return output;
}

PYBIND11_MODULE(pixel_bridge, module)
{
    module.doc() = "C++ pixel processing examples";
    module.def("pixel_invert", &invert_from_python,
               "Invert a one-dimensional uint8 NumPy array");
}