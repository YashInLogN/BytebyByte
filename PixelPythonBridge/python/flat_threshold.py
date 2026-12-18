import numpy as np
import flatten_threshold

pixels = np.array([100, 127, 128, 255, 0], dtype=np.uint8)
threshold = 128
result = flatten_threshold.flat_threshold(pixels, threshold)

print(f"Input: {pixels}")
print(f"Output: {result}")

expected = np.array([0, 0, 255, 255, 0], dtype=np.uint8)

assert np.array_equal(result, expected)

print("PASS")