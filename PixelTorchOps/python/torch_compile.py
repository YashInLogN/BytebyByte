import torch
import time
from torch.utils.cpp_extension import load
from torch.utils.benchmark import Timer

from pathlib import Path

root = Path(__file__).resolve().parents[1]

load(
    name="pixel_torch_ops",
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

    torch._check(mode in ("auto", "neon", "portable"))

    return torch.empty_like(input)

# @torch.compiler.disable
# def normalize(x):
#     return x.float() / 255.0

def preprocess(x):
    inverted = torch.ops.pixel_ops.invert(x)
    return inverted.float() / 255.0

# def inspect_backend(graph_module, example_inputs):
#     print(graph_module)
#     return graph_module.forward

x = torch.randint(
    0, 256, (1080, 1920), dtype=torch.uint8
)

compiled_preprocess = torch.compile(
    preprocess,
    fullgraph=True
)

start = time.perf_counter()
actual = compiled_preprocess(x)
elapsed = time.perf_counter() - start


print(f"Compiled head: {elapsed:.3f} secs")

expected = preprocess(x)
torch.testing.assert_close(actual, expected)
print("PASS")

for name, function in [
    ("Eager", preprocess),
    ("Compiled", compiled_preprocess)
]:
    measurement = Timer(
        stmt="function(x)",
        globals={"function": function, "x": x},
        num_threads=1
    ).blocked_autorange(min_run_time=1.0)

    print(f"{name}: {measurement.median * 1000:.3f} ms")

# report = torch.library.opcheck(
#     torch.ops.pixel_ops.invert.default,
#     (x, "auto")
# )

# print(report)