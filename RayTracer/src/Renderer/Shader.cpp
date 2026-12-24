
#include "Shader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

std::string Shader::LoadShaderSource(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
        throw std::runtime_error("Failed to open compute shader: " + path);

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

GLuint Shader::CompileComputeShader(const std::string& source)
{
    GLuint shader = glCreateShader(GL_COMPUTE_SHADER);

    const char* sourcePtr = source.c_str();

    glShaderSource(shader, 1, &sourcePtr, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');

        glGetShaderInfoLog(
            shader,
            logLength,
            nullptr,
            log.data()
        );

        glDeleteShader(shader);

        throw std::runtime_error(
            "Compute shader compilation failed:\n" + log
        );
    }

    return shader;
}

Shader::Shader(const std::string& computeShaderPath)
{
    std::string source = LoadShaderSource(computeShaderPath);

    GLuint shader = CompileComputeShader(source);

    m_Program = glCreateProgram();

    glAttachShader(m_Program, shader);
    glLinkProgram(m_Program);

    glDeleteShader(shader);

    GLint success = GL_FALSE;
    glGetProgramiv(m_Program, GL_LINK_STATUS, &success);

    if (!success)
    {
        GLint logLength = 0;
        glGetProgramiv(m_Program, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');

        glGetProgramInfoLog(
            m_Program,
            logLength,
            nullptr,
            log.data()
        );

        glDeleteProgram(m_Program);
        m_Program = 0;

        throw std::runtime_error(
            "Compute program linking failed:\n" + log
        );
    }
}

Shader::~Shader()
{
    if (m_Program != 0)
        glDeleteProgram(m_Program);
}
