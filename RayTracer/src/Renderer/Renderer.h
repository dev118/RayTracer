
#pragma once

#include <glad/gl.h>
#include "Frame.h"

class Renderer
{
public:
    Renderer(int width, int height);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void Render(const Frame& frame);

private:
    GLuint m_TextureID = 0;
    GLuint m_FBO = 0;
};
