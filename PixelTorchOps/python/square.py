import torch
from pathlib import Path

from torch.utils.cpp_extension import load

root = Path(__file__).resolve().parents[1]

load(
    name="pixel_torch_ops",
    sources=[str(root / "src" / "square.cpp")],
    extra_cflags=[
        "-O2",
    ],
    is_python_module=False,
    verbose=True
)

@torch.library.register_fake("square_ops::square")
def square_fake(input):
    torch._check(input.device.type == "cpu")
    torch._check(input.dtype == torch.float32 or input.dtype == torch.float64)

    return input * input

def setup_context(ctx, inputs, output):
    (x,) = inputs
    ctx.save_for_backward(x)

def square_backward(ctx, grad_output):
    (x,) = ctx.saved_tensors

    return grad_output * 2 * x


torch.library.register_autograd(
    "square_ops::square",
    square_backward,
    setup_context = setup_context
)

def loss_function(x):
    return torch.ops.square_ops.square(x).sum()

x = torch.tensor([1.0, 3.0, 4.0], dtype=torch.float64, requires_grad=True)
y = torch.tensor([2.0, 5.0, 6.0], dtype=torch.float32, requires_grad=True)

passed = torch.autograd.gradcheck(
    torch.ops.square_ops.square,
    (x, ),
)

compiled_loss = torch.compile(loss_function, fullgraph=True)

loss = compiled_loss(x)

loss.backward()

print(x.grad)

report = torch.library.opcheck(
    torch.ops.square_ops.square,
    (x, ),
)

print(report)

print("Gradcheck: ", passed)

def loss_function_(x):
    return torch.ops.square_ops.square(x).sum()

loss_ = loss_function_(y)

loss_.backward()

print(y.grad)

