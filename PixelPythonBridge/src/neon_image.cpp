#include "image.hpp"

#include <arm_neon.h>

std::vector<std::uint8_t> neon_image(
    GrayScaleImage image,
    std::uint8_t threshold)
{
    if(image.stride_bytes < image.width){
        throw std::invalid_argument("Stride bytes are small");
    }

    if(image.width == 0 || image.height == 0){
        return {};
    }

    if(image.stride_bytes < 0){
        throw std::invalid_argument("Strides must be non-negative");
    }

    if(image.width > std::numeric_limits<std::size_t>::max()/ image.height){
        throw std::invalid_argument("Image dimensions are large");
    }

    std::size_t last_row = image.height - 1;

    if(last_row > (std::numeric_limits<std::size_t>::max() - image.width) / image.stride_bytes){
        throw std::invalid_argument("Image dimensions are large");
    }

    std::size_t required_input_size = last_row * image.stride_bytes + image.width;

    std::size_t output_size = image.width * image.height;
    if(image.pixels.size() < required_input_size){
        throw std::invalid_argument("Image dimensions are small");
    }

    std::vector<std::uint8_t> output(output_size);

    const uint8x16_t threshold_v = vdupq_n_u8(threshold);

    for(std::size_t row = 0; row < image.height; ++row){
        std::size_t col = 0;
        for(; image.width - col >= 16; col += 16){
            const std::size_t source = row * image.stride_bytes + col;
            const std::size_t destination = row * image.width + col;
            const uint8x16_t pixel_v = vld1q_u8(image.pixels.data() + source);

            const uint8x16_t mask = vcgeq_u8(pixel_v, threshold_v);

            const uint8x16_t result = vbslq_u8(mask, vdupq_n_u8(255), vdupq_n_u8(0));

            vst1q_u8(output.data() + destination, result);
        }
        for(; col < image.width; ++col){
            const std::size_t source = row * image.stride_bytes + col;
            const std::size_t destination = row * image.width + col;
            output[destination] = image.pixels[source] >= threshold ? 255 : 0;
        }
    }

    return output;

}