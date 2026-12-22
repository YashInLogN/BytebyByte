import torch
from torch.utils.benchmark import Timer
import time
# from torch.utils.cpp_extension import load

# from pathlib import Path

# root = Path(__file__).resolve().parents[1]

# load(
#     name="pixel_torch_ops",
#     sources=[str(root/ "src"/ "pixel_dispatch.py")],
#     extra_cflags=[
#         "-O2",
#     ],
#     is_python_module=False,
#     verbose=True
# )

def preprocess(x):
    return (x * 2 + 3)/ 255

x = torch.rand(1_000_000, dtype=torch.float32)


compiled_preprocess = torch.compile(preprocess)

start = time.perf_counter()
compiled_result = compiled_preprocess(x)
elapsed = time.perf_counter() - start

eager_result = preprocess(x)
torch.testing.assert_close(eager_result, compiled_result)

print(f"First compiled call: {elapsed:.3f} seconds")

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

    