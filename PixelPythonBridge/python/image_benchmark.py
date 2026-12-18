import statistics
import time

import numpy as np
import grayscale_image as bridge


def expect_error(error_type, function):
    try:
        function()
    except error_type:
        return
    raise AssertionError(f"Expected {error_type.__name__}")


def make_padded_image(width, height, padding=5, seed=12345):
    stride = width + padding

    # Padding is deliberately 250. It must not be treated as image pixels.
    storage = np.full(height * stride, 250, dtype=np.uint8)
    image = np.ndarray(
        shape=(height, width),
        dtype=np.uint8,
        buffer=storage,
        strides=(stride, 1),
    )

    rng = np.random.default_rng(seed)
    image[:] = rng.integers(
        0, 256, size=(height, width), dtype=np.uint8
    )

    return image


def check_image(image, threshold):
    original = image.copy()

    actual = bridge.threshold_image(image, threshold)
    expected = np.where(
        image >= threshold,
        np.uint8(255),
        np.uint8(0),
    )

    assert actual.shape == image.shape
    assert actual.dtype == np.uint8
    assert np.array_equal(actual, expected)
    assert np.array_equal(image, original), "Input image was modified"


def check_correctness_and_errors():
    # Empty dimensions.
    for shape in ((0, 7), (4, 0), (0, 0)):
        image = np.empty(shape, dtype=np.uint8)
        result = bridge.threshold_image(image, 128)
        assert result.shape == shape
        assert result.dtype == np.uint8
        assert result.size == 0

    # Vector widths below, at, and above 16-byte NEON chunks.
    # Every row has padding.
    for width in (15, 16, 17, 31, 32, 33):
        image = make_padded_image(width, height=2)
        for threshold in (0, 128, 255):
            check_image(image, threshold)

    # Invalid values and unsupported layouts.
    valid = np.array(
        [[0, 127, 128, 255],
         [10, 20, 30, 40]],
        dtype=np.uint8,
    )

    expect_error(ValueError, lambda: bridge.threshold_image(valid, -1))
    expect_error(ValueError, lambda: bridge.threshold_image(valid, 256))
    expect_error(
        TypeError,
        lambda: bridge.threshold_image(valid.astype(np.uint16), 128),
    )
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(valid.reshape(-1), 128),
    )
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(valid.reshape(1, 2, 4), 128),
    )

    column_sliced = np.arange(32, dtype=np.uint8).reshape(2, 16)[:, ::2]
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(column_sliced, 8),
    )

    reversed_rows = valid[::-1, :]
    assert reversed_rows.strides[0] < 0
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(reversed_rows, 128),
    )

    print("PASS: correctness, empty dimensions, vector tails, and input validation")


def numpy_threshold(image, threshold):
    return np.where(
        image >= threshold,
        np.uint8(255),
        np.uint8(0),
    )


def measure_per_call(function, image, threshold, repetitions):
    last_result = None

    start = time.perf_counter()
    for _ in range(repetitions):
        last_result = function(image, threshold)
    elapsed_seconds = time.perf_counter() - start

    milliseconds_per_call = elapsed_seconds * 1000 / repetitions
    return milliseconds_per_call, last_result


def benchmark():
    width = 1920
    height = 1080
    threshold = 128
    repetitions_per_sample = 5
    sample_count = 7

    # Build the padded input before timing.
    image = make_padded_image(width, height, padding=16)
    original = image.copy()

    functions = {
        "NumPy": numpy_threshold,
        "C++/NEON bridge": bridge.threshold_image,
    }

    expected = numpy_threshold(image, threshold)

    # Verify outputs before measuring.
    for name, function in functions.items():
        actual = function(image, threshold)
        assert actual.shape == image.shape
        assert actual.dtype == np.uint8
        assert np.array_equal(actual, expected), f"{name} result differs"

    # Warm each path before collecting timings.
    for function in functions.values():
        function(image, threshold)

    numpy_times = []
    neon_times = []

    # Alternate which implementation runs first in each sample.
    for sample in range(sample_count):
        order = (
            [("NumPy", numpy_threshold), ("C++/NEON bridge", bridge.threshold_image)]
            if sample % 2 == 0
            else [("C++/NEON bridge", bridge.threshold_image), ("NumPy", numpy_threshold)]
        )

        results = {}

        for name, function in order:
            elapsed, result = measure_per_call(
                function, image, threshold, repetitions_per_sample
            )
            assert np.array_equal(result, expected), f"{name} result differs"
            results[name] = elapsed

        numpy_times.append(results["NumPy"])
        neon_times.append(results["C++/NEON bridge"])

    assert np.array_equal(image, original), "Benchmark modified input"

    numpy_median = statistics.median(numpy_times)
    neon_median = statistics.median(neon_times)
    speedup = numpy_median / neon_median

    print(f"\nImage: {width} x {height}, row padding: 16 bytes")
    print(f"NumPy median:          {numpy_median:.3f} ms/call")
    print(f"C++/NEON median:       {neon_median:.3f} ms/call")
    print(f"NumPy / C++ speed ratio: {speedup:.2f}x")


if __name__ == "__main__":
    check_correctness_and_errors()
    benchmark()