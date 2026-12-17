import numpy as np
import pixel_bridge


pixels = np.array([10, 20, 30, 50, 250], dtype=np.uint8)
inverted = pixel_bridge.pixel_invert(pixels)

print(f"Input: {pixels}")
print(f"Output: {inverted}")

expected = np.array([245, 235, 225, 205, 5], dtype=np.uint8)
assert np.array_equal(expected, inverted)

print("PASS")