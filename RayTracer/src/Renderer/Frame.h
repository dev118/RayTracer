#pragma once

#include <cstdint>
#include <vector>
#include <algorithm>
#include <cstddef>

struct Frame
{
    int width;
    int height;

    std::vector<uint32_t> pixelBuffer;

    Frame(int width, int height);

    void set_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);

    void clear_screen(uint8_t r, uint8_t g, uint8_t b);
};
