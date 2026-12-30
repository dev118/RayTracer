#include "Shader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <unordered_set>

#include <iostream>

namespace
{
    std::string LoadShaderFile(const std::filesystem::path& path, std::unordered_set<std::string>& includeStack)
    {
        const auto absolutePath = std::filesystem::weakly_canonical(path);

        const std::string pathString = absolutePath.string();

        if (!includeStack.insert(pathString).second)
            throw std::runtime_error(
                "Circular shader include detected: " + pathString
            );

        std::ifstream file(absolutePath);

        if (!file.is_open())
            throw std::runtime_error(
                "Failed to open shader file: " + pathString
            );

        std::stringstream result;
        std::string line;

        while (std::getline(file, line))
        {
            const size_t first = line.find_first_not_of(" \t");

            if (first != std::string::npos &&
                line.compare(first, 8, "#include") == 0)
            {
                const size_t quoteStart = line.find('"', first + 8);
                const size_t quoteEnd = line.find('"', quoteStart + 1);

                if (quoteStart == std::string::npos ||
                    quoteEnd == std::string::npos)
                {
                    throw std::runtime_error(
                        "Invalid shader include in: " + pathString
                    );
                }

                const std::string includeName =
                    line.substr(quoteStart + 1,
                        quoteEnd - quoteStart - 1);

                const auto includePath =
                    absolutePath.parent_path() / includeName;

                result << LoadShaderFile(includePath, includeStack);
                result << '\n';
            }
            else
            {
                result << line << '\n';
            }
        }

        includeStack.erase(pathString);

        return result.str();
    }
}


std::string Shader::LoadShaderSource(const std::string& path)
{
    std::unordered_set<std::string> includeStack;

    std::string source = LoadShaderFile(path, includeStack);

    std::ofstream debugFile("combined_shader.comp");
    debugFile << source;

    return LoadShaderFile(path, includeStack);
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

    std::cout << source;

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
