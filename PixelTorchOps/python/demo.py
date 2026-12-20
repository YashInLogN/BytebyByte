from pathlib import Path

import torch
from torch.utils.cpp_extension import load

from torch.utils.benchmark import Timer

root = Path(__file__).resolve().parents[1]


load(
    name="pixel_torch_ops",
    sources=[
        str(root / "src" / "neon_pixel_invert.cpp"),
        str(root / "src" / "pixel_invert.cpp")
        ],
    extra_cflags=[
        "-O2",
        "-Rpass=loop-vectorize",
        "-Rpass-missed=loop-vectorize",
        "-Rpass-analysis=loop-vectorize"
        ],
    is_python_module=False,
    verbose=True, 
)

x = torch.randint(
    0, 256, (1080, 1920), dtype=torch.uint8
)

scalar = torch.ops.pixel_ops.invert(x)
neon = torch.ops.neon_pixel_ops.invert(x)
expected = 255 - x

assert torch.equal(scalar, expected)
assert torch.equal(neon, expected)

expressions = [
    ("Scalar C++", "torch.ops.pixel_ops.invert(x)"),
    ("NEON C++", "torch.ops.neon_pixel_ops.invert(x)"),
    ("PyTorch", "255 - x"),
]

for name, expression in expressions:
    timer = Timer(
        stmt=expression,
        globals={"torch": torch, "x": x},
        num_threads=1,
    )

    measurement = timer.blocked_autorange(min_run_time=1.0)

    print(f"{name}: {measurement.median * 1000:.3f} ms")

