#ifndef LOW_LIGHT_ENHANCER_H
#define LOW_LIGHT_ENHANCER_H

#include <cstdint>

/**
 * @brief Real-Time Low-Light Video Enhancer
 *
 * Lightweight frame-by-frame video enhancement module optimized
 * for Android NDK execution. Designed for real-time, on-device
 * low-light enhancement with optional temporal smoothing.
 *
 * Input format: RGB (uint8)
 * Output format: RGB (uint8)
 */
class LowLightEnhancer {
public:
    /**
     * @brief Constructor
     *
     * @param width   Frame width in pixels
     * @param height  Frame height in pixels
     */
    LowLightEnhancer(int width, int height);

    /**
     * @brief Destructor
     */
    ~LowLightEnhancer();

    /**
     * @brief Process a single video frame
     *
     * Applies low-light enhancement and optional temporal smoothing.
     *
     * @param input          Pointer to input RGB frame buffer
     * @param output         Pointer to output RGB frame buffer
     * @param previousFrame  Pointer to previous enhanced frame (nullable)
     */
    void process(
            const uint8_t* input,
            uint8_t* output,
            const uint8_t* previousFrame = nullptr
    );

private:
    int mWidth;
    int mHeight;

    /**
     * @brief Core per-frame enhancement logic
     */
    void enhanceFrame(
            const uint8_t* input,
            uint8_t* output
    );

    /**
     * @brief Temporal smoothing to reduce flicker
     *
     * @param current   Current enhanced frame
     * @param previous  Previous enhanced frame
     * @param alpha     Blend factor (0–1)
     */
    void temporalSmooth(
            uint8_t* current,
            const uint8_t* previous,
            float alpha
    );
};

#endif // LOW_LIGHT_ENHANCER_H
