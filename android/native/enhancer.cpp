#include "enhancer.h"

#include <android/log.h>
#include <cmath>
#include <algorithm>

#define LOG_TAG "LowLightEnhancer"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// --------------------------------------------------
// Constructor / Destructor
// --------------------------------------------------

LowLightEnhancer::LowLightEnhancer(int width, int height)
        : mWidth(width), mHeight(height) {
    LOGI("LowLightEnhancer initialized (%dx%d)", width, height);
}

LowLightEnhancer::~LowLightEnhancer() {
    LOGI("LowLightEnhancer destroyed");
}

// --------------------------------------------------
// Core Enhancement Logic
// --------------------------------------------------

void LowLightEnhancer::enhanceFrame(
        const uint8_t* input,
        uint8_t* output
) {
    if (!input || !output) {
        LOGE("Null input or output buffer");
        return;
    }

    // Parameters tuned for real-time mobile enhancement
    const float gamma = 0.6f;        // Gamma < 1 brightens image
    const float gain  = 1.4f;        // Global gain
    const int   size  = mWidth * mHeight * 3;

    for (int i = 0; i < size; i++) {
        float normalized = input[i] / 255.0f;

        // Gamma correction
        float enhanced = std::pow(normalized, gamma);

        // Gain adjustment
        enhanced *= gain;

        // Clamp and convert back to uint8
        enhanced = std::min(1.0f, std::max(0.0f, enhanced));
        output[i] = static_cast<uint8_t>(enhanced * 255.0f);
    }
}

// --------------------------------------------------
// Optional Temporal Smoothing (lightweight)
// --------------------------------------------------

void LowLightEnhancer::temporalSmooth(
        uint8_t* current,
        const uint8_t* previous,
        float alpha
) {
    if (!current || !previous) return;

    const int size = mWidth * mHeight * 3;

    for (int i = 0; i < size; i++) {
        current[i] = static_cast<uint8_t>(
                alpha * current[i] + (1.0f - alpha) * previous[i]
        );
    }
}

// --------------------------------------------------
// Public API (single-call interface)
// --------------------------------------------------

void LowLightEnhancer::process(
        const uint8_t* input,
        uint8_t* output,
        const uint8_t* previousFrame
) {
    enhanceFrame(input, output);

    // Optional temporal smoothing if previous frame exists
    if (previousFrame) {
        temporalSmooth(output, previousFrame, 0.85f);
    }
}
