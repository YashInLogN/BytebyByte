import torch
from torch.utils.cpp_extension import load

from pathlib import Path

root = Path(__file__).resolve().parents[1]

load(
    name="pixel_torch_ops",
    sources=[str(root / "src" / "pixel_dispatch.cpp")],
    extra_cflags=[
        "-O2",
    ],
    is_python_module=False,
    verbose=True
)


large = torch.arange(35, dtype=torch.uint8)

neon = torch.ops.pixel_ops.invert(large, "neon")
portable = torch.ops.pixel_ops.invert(large, "portable")
auto = torch.ops.pixel_ops.invert(large)

assert torch.equal(neon, portable)
assert torch.equal(portable, auto)
assert torch.equal(auto, 255 - large)

print("All modes pass.")

invalid = torch.ops.pixel_ops.invert(large, "invalid")