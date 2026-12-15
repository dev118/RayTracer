#pragma once

#include <cstdint>

class Renderer
{
public:
    Renderer(int width, int height);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void Render(const uint32_t* pixelBuffer);

private:
    unsigned int m_Texture = 0;
    unsigned int m_VAO = 0;

    int m_Width;
    int m_Height;
};