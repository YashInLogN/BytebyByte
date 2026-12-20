#include<ATen/ATen.h>
#include<torch/library.h>
#include<cstdint>
#include<string>

#if defined(__aarch64__) && defined(__ARM_NEON)
#include<arm_neon.h>
#define PIXEL_HAS_NEON 1
#else
#define PIXEL_HAS_NEON 0
#endif

namespace {
    void invert_portable_kernel(
        const std::uint8_t* src,
        std::uint8_t* dst,
        std::int64_t n
    )
    {
        std::int64_t i = 0;
        for(; i < n; ++i){
            dst[i] = static_cast<std::uint8_t>(255 - src[i]);
        }
    }

    #if PIXEL_HAS_NEON

    void neon_invert_kernel(
        const std::uint8_t* src,
        std::uint8_t* dst,
        std::int64_t n
    )
    {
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
    }

    #endif

    at::Tensor invert_pixels_cpu(const at::Tensor& input, const std::string& mode)
    {
        TORCH_CHECK(input.device().is_cpu());
        TORCH_CHECK(input.layout() == at::kStrided);
        TORCH_CHECK(input.scalar_type() == at::kByte);
        TORCH_CHECK(input.is_contiguous());

        at::Tensor output = at::empty_like(input);

        const auto* src = input.data_ptr<std::uint8_t>();
        auto* dst = output.data_ptr<std::uint8_t>();

        const std::int64_t n = input.numel();

        if(mode == "portable"){
            invert_portable_kernel(src, dst, n);
        }
        else if(mode == "neon"){
            #if PIXEL_HAS_NEON
            neon_invert_kernel(src, dst, n);
            #else
            TORCH_CHECK(false, "Neon is unavailable is in build");
            #endif
        }
        else if(mode == "auto"){
            #if PIXEL_HAS_NEON
            if(n >= 16){
                neon_invert_kernel(src, dst, n);
            }else{
                invert_portable_kernel(src, dst, n);
            }
            #else
            invert_portable_kernel(src, dst, n);
            #endif
        }else{
            TORCH_CHECK(false, "Unknown kernel mode: ", mode);
        }

        return output;
    }
};

TORCH_LIBRARY(pixel_ops, m)
{
    m.def("invert(Tensor input, str mode=\"auto\") -> Tensor");
};

TORCH_LIBRARY_IMPL(pixel_ops, CPU, m)
{
    m.impl("invert", &invert_pixels_cpu);
};