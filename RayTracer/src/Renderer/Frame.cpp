#include "Frame.h"

Frame::Frame(int width, int height)
    : width(width),
    height(height),
    pixelBuffer(static_cast<std::size_t>(width)* height)
{
}

void Frame::set_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;

    std::size_t index = static_cast<std::size_t>(y) * width + x;

    pixelBuffer[index] =
        uint32_t(r) |
        (uint32_t(g) << 8) |
        (uint32_t(b) << 16) |
        (uint32_t(255) << 24);
}

void Frame::clear_screen(uint8_t r, uint8_t g, uint8_t b)
    {
        uint32_t color =
            uint32_t(r) |
            (uint32_t(g) << 8) |
            (uint32_t(b) << 16) |
            (uint32_t(255) << 24);

        std::fill(pixelBuffer.begin(), pixelBuffer.end(), color);
    }
