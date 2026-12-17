#include <threshold_gray_image_view.hpp>

#include<vector>
#include<span>
#include<cstdint>

std::vector<std::uint8_t> pixel_threshold_view(
    GrayImageView image,
    std::uint8_t threshold)
{
    if(image.stride_bytes < image.width){
        throw std::invalid_argument("Image stride is too smaller");
    }

    if(image.height == 0 || image.width == 0){
        return {};
    }

    if(image.width > std::numeric_limits<std::size_t>::max()/ image.height){
        throw std::invalid_argument("Image dimensions are too large");
    }

    const std::size_t last_row = image.height - 1;

    const std::size_t output_size = image.height * image.width;

    if(last_row > (std::numeric_limits<std::size_t>::max() - image.width) / image.stride_bytes){
        throw std::invalid_argument("Image dimensions are too large");
    }

    const std::size_t required_input_size = last_row * image.stride_bytes + image.width;

    if(image.pixels.size() < required_input_size){
        throw std::invalid_argument("Image dimensions are too small");
    }

    std::vector<uint8_t> output(output_size);

    for(std::size_t row = 0; row < image.height; ++row){
        const std::uint8_t* input_row = image.pixels.data() + row * image.stride_bytes;

        std::uint8_t* output_row = output.data() + row * image.width;

        for(std::size_t col = 0; col < image.width; ++col){
            output_row[col] = input_row[col] >= threshold ? 255 : 0;
        }
    }
    return output;
}