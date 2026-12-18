import numpy as np
import grayscale_image as bridge


def expect_error(error_type, function):
    try:
        function()
    except error_type:
        return
    raise AssertionError(f"Expected {error_type.__name__}")


def make_padded_image(width, height=2, padding=5):
    stride = width + padding

    # Padding has a sentinel value. The output must threshold active pixels only.
    storage = np.full(height * stride, 250, dtype=np.uint8)

    for row in range(height):
        values = (np.arange(width) * 37 + row * 71) % 256
        start = row * stride
        storage[start : start + width] = values.astype(np.uint8)

    image = np.ndarray(
        shape=(height, width),
        dtype=np.uint8,
        buffer=storage,
        strides=(stride, 1),
    )
    return image


def check_valid_image(image, threshold):
    original = image.copy()

    actual = bridge.threshold_image(image, threshold)
    expected = np.where(image >= threshold, 255, 0).astype(np.uint8)

    assert actual.shape == image.shape, (
        f"shape mismatch: got {actual.shape}, expected {image.shape}"
    )
    assert actual.dtype == np.uint8, f"wrong output dtype: {actual.dtype}"
    assert np.array_equal(actual, expected), (
        f"wrong values for shape={image.shape}, threshold={threshold}"
    )
    assert np.array_equal(image, original), "function modified its input"


def main():
    # Empty dimensions.
    for shape in ((0, 7), (4, 0), (0, 0)):
        image = np.empty(shape, dtype=np.uint8)
        result = bridge.threshold_image(image, 128)
        assert result.shape == shape
        assert result.dtype == np.uint8
        assert result.size == 0
    print("PASS: empty dimensions")

    # Widths around the 16-byte NEON vector width.
    # Each row also has padding.
    for width in (15, 16, 17, 31, 32, 33):
        image = make_padded_image(width)

        for threshold in (0, 128, 255):
            check_valid_image(image, threshold)

    print("PASS: padded rows, vector boundaries, thresholds, output, input unchanged")

    # Reject unsupported inputs.
    valid = np.array([[0, 127, 128, 255]], dtype=np.uint8)

    expect_error(
        ValueError,
        lambda: bridge.threshold_image(valid, -1),
    )
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(valid, 256),
    )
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
        lambda: bridge.threshold_image(valid.reshape(1, 1, 4), 128),
    )

    # The wrapper currently supports adjacent columns and non-negative row strides.
    column_sliced = np.arange(16, dtype=np.uint8).reshape(2, 8)[:, ::2]
    expect_error(
        ValueError,
        lambda: bridge.threshold_image(column_sliced, 8),
    )

    print("PASS: rejected invalid thresholds, dtypes, shapes, and strides")
    print("All image bridge checks passed")


if __name__ == "__main__":
    main()