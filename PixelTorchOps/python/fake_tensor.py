import torch
from torch.utils.cpp_extension import load

from pathlib import Path

root = Path(__file__).resolve().parents[1]

load(
    name="torch_pixel_ops",
    sources=[str(root / "src" / "pixel_dispatch.cpp")],
    extra_cflags=[
        "-O2"
    ],
    is_python_module=False,
    verbose=True
)

@torch.library.register_fake("pixel_ops::invert")
def invert_fake(input, mode="auto"):
    torch._check(input.device.type == "cpu")
    torch._check(input.layout == torch.strided)
    torch._check(input.dtype == torch.uint8)
    torch._check(input.is_contiguous())

    torch._check(mode in ("auto", "portable", "neon"))

    return torch.empty_like(input)

def preprocess(x):
    inverted = torch.ops.pixel_ops.invert(x)
    return inverted.float()/ 255.0


x = torch.arange(35, dtype=torch.uint8)

eager_result = preprocess(x)

compiled = torch.compile(preprocess)
compiled_result = compiled(x)

torch.testing.assert_close(eager_result, compiled_result)

report = torch.library.opcheck(
    torch.ops.pixel_ops.invert.default,
    (x, "auto"),
)

print(report)