import torch
from torch.utils.cpp_extension import load
from torch.utils.benchmark import Timer

from pathlib import Path

root = Path(__file__).resolve().parents[1]

load(
    name="pixel_torch_ops",
    sources=[
        str(root / "src" / "transpose_stride.cpp"),
        str(root / "src" / "handle_transpose.cpp")
        ],
    extra_cflags=[
        "-O2",
    ],
    is_python_module=False,
    verbose=True,
)

x = torch.randint(
    0, 256, (1080, 1920), dtype=torch.uint8
)

copy_result = torch.ops.pixel_ops.invert(x.T)
stride_result = torch.ops.strided_pixel_ops.invert(x.T)
expected = 255 - x.T.contiguous()

assert torch.equal(copy_result, expected)
assert torch.equal(stride_result, expected)

expressions = [
    ("Copy", "torch.ops.pixel_ops.invert(x.T)"),
    ("Stride", "torch.ops.strided_pixel_ops.invert(x.T)"),
    ("Pytorch", "255 - x.T.contiguous()")
]

for name, expression in expressions:
    timer = Timer(
        stmt=expression,
        globals= {"torch": torch, "x": x},
        num_threads=1
    )

    measurement = timer.blocked_autorange(min_run_time=1.0)
    
    print(f"{name}: {measurement.median * 1000:.3f} ms")



