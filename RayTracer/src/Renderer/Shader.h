#pragma once

#include <glad/gl.h>
#include <string>

class Shader
{
public:
    explicit Shader(const std::string& computeShaderPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    GLuint GetProgram() const { return m_Program; }

private:
    GLuint m_Program = 0;

    std::string LoadShaderSource(const std::string& path);
    GLuint CompileComputeShader(const std::string& source);
};
