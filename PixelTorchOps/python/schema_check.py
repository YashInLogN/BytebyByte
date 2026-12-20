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

for mode in ["auto", "neon", "portable"]:
    x = torch.tensor([0, 10, 100, 255], dtype=torch.uint8)

    original = x.clone()

    result = torch.ops.pixel_ops.invert(x)

    torch.testing.assert_close(result, 255 - x)

    torch.testing.assert_close(x, original)

# assert result.shape == x.shape
# assert result.dtype == x.dtype
# assert result.device == x.device

    report = torch.library.opcheck(
        torch.ops.pixel_ops.invert.default,
        (x, mode),
        test_utils=("test_schema",),
    )

    print(report)