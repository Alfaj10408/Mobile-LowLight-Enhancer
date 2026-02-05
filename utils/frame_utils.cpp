#include <cstdint>
#include <algorithm>

/*
 * Frame Utilities
 *
 * Provides fast YUV <-> RGB conversion utilities commonly used
 * in Android camera pipelines. Designed for real-time execution
 * in Android NDK environments.
 *
 * Input format:
 *   - YUV420 (NV21 / YUV420SP-style)
 * Output format:
 *   - RGB (uint8)
 */

// Clamp helper
static inline uint8_t clampToUint8(int value) {
    return static_cast<uint8_t>(
            value < 0 ? 0 : (value > 255 ? 255 : value)
    );
}

/**
 * Convert YUV420 (NV21) frame to RGB
 *
 * @param yuv      Input YUV buffer
 * @param rgb      Output RGB buffer
 * @param width    Frame width
 * @param height   Frame height
 */
void YUV420ToRGB(
        const uint8_t* yuv,
        uint8_t* rgb,
        int width,
        int height
) {
    const int frameSize = width * height;

    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {

            int yIndex = j * width + i;
            int uvIndex = frameSize + (j >> 1) * width + (i & ~1);

            int Y = yuv[yIndex] & 0xff;
            int V = yuv[uvIndex] & 0xff;
            int U = yuv[uvIndex + 1] & 0xff;

            // YUV to RGB conversion
            int C = Y - 16;
            int D = U - 128;
            int E = V - 128;

            int R = (298 * C + 409 * E + 128) >> 8;
            int G = (298 * C - 100 * D - 208 * E + 128) >> 8;
            int B = (298 * C + 516 * D + 128) >> 8;

            int rgbIndex = (j * width + i) * 3;
            rgb[rgbIndex]     = clampToUint8(R);
            rgb[rgbIndex + 1] = clampToUint8(G);
            rgb[rgbIndex + 2] = clampToUint8(B);
        }
    }
}

/**
 * Convert RGB frame to grayscale Y channel (for preview or debugging)
 *
 * @param rgb      Input RGB buffer
 * @param y        Output luminance buffer
 * @param width    Frame width
 * @param height   Frame height
 */
void RGBToY(
        const uint8_t* rgb,
        uint8_t* y,
        int width,
        int height
) {
    const int size = width * height;

    for (int i = 0; i < size; i++) {
        int r = rgb[i * 3];
        int g = rgb[i * 3 + 1];
        int b = rgb[i * 3 + 2];

        // Luma approximation
        y[i] = static_cast<uint8_t>(
                (77 * r + 150 * g + 29 * b) >> 8
        );
    }
}
