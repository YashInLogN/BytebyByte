import torch

x = torch.tensor([2.0, 3.0], requires_grad=True)

y = x * x

loss = y.sum()

print("Input: ", x.tolist())
print("Output: ", y.tolist())
print("loss: ", loss.tolist())


print("x grad_fun: ", x.grad_fn)
print("y grad_fun: ", y.grad_fn)
print("loss grad_fun: ", loss.grad_fn)
loss.backward()

print("Gradient: ", x.grad)