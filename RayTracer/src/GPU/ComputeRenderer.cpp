#include "ComputeRenderer.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

std::string ComputeRenderer::LoadShaderSource(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
        throw std::runtime_error("Failed to open compute shader: " + path);

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

GLuint ComputeRenderer::CompileComputeShader(const std::string& source)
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

ComputeRenderer::ComputeRenderer(const std::string& shaderPath, int width, int height)
    : m_Width(width), m_Height(height)
{
    std::string source = LoadShaderSource(shaderPath);

    GLuint shader = CompileComputeShader(source);

    m_ComputeProgram = glCreateProgram();

    glAttachShader(m_ComputeProgram, shader);
    glLinkProgram(m_ComputeProgram);

    glDeleteShader(shader);

    GLint success = GL_FALSE;
    glGetProgramiv(m_ComputeProgram, GL_LINK_STATUS, &success);

    if (!success)
    {
        GLint logLength = 0;
        glGetProgramiv(m_ComputeProgram, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');

        glGetProgramInfoLog(
            m_ComputeProgram,
            logLength,
            nullptr,
            log.data()
        );

        glDeleteProgram(m_ComputeProgram);
        m_ComputeProgram = 0;

        throw std::runtime_error(
            "Compute program linking failed:\n" + log
        );
    }

    CreateOutputTexture();
    CreateOutputFramebuffer();
}

ComputeRenderer::~ComputeRenderer()
{   
    if (m_CameraBuffer)
        glDeleteBuffers(1, &m_CameraBuffer);

    if (m_BVHBuffer != 0)
        glDeleteBuffers(1, &m_BVHBuffer);

    if (m_SphereBuffer != 0)
        glDeleteBuffers(1, &m_SphereBuffer);

    if (m_OutputFramebuffer != 0)
        glDeleteFramebuffers(1, &m_OutputFramebuffer);

    if (m_OutputTexture != 0)
        glDeleteTextures(1, &m_OutputTexture);

    if (m_ComputeProgram != 0)
        glDeleteProgram(m_ComputeProgram);
}

void ComputeRenderer::Dispatch()
{
    glUseProgram(m_ComputeProgram);

    GLint sphereCountLocation =
        glGetUniformLocation(m_ComputeProgram, "sphereCount");

    glUniform1ui(sphereCountLocation, m_SphereCount);

    GLint nodeCountLocation =
        glGetUniformLocation(m_ComputeProgram, "nodeCount");

    glUniform1ui(nodeCountLocation, m_BVHNodeCount);

    glBindImageTexture(
        0,
        m_OutputTexture,
        0,
        GL_FALSE,
        0,
        GL_WRITE_ONLY,
        GL_RGBA8
    );

    constexpr GLuint GROUP_SIZE_X = 16;
    constexpr GLuint GROUP_SIZE_Y = 16;

    GLuint groupsX = (m_Width + GROUP_SIZE_X - 1) / GROUP_SIZE_X;
    GLuint groupsY = (m_Height + GROUP_SIZE_Y - 1) / GROUP_SIZE_Y;

    glDispatchCompute(groupsX, groupsY, 1);

    glMemoryBarrier(GL_FRAMEBUFFER_BARRIER_BIT);

    glBindImageTexture(0, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA8);
}

void ComputeRenderer::Present(int windowWidth, int windowHeight)
{
    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_OutputFramebuffer);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

    glReadBuffer(GL_COLOR_ATTACHMENT0);
    glDrawBuffer(GL_BACK);

    glBlitFramebuffer(
        0, 0,
        m_Width, m_Height,
        0, 0,
        windowWidth, windowHeight,
        GL_COLOR_BUFFER_BIT,
        GL_NEAREST
    );

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ComputeRenderer::SetSpheres(const std::vector<GPUSphere>& spheres)
{
    m_SphereCount = static_cast<GLuint>(spheres.size());

    if (m_SphereBuffer == 0)
        glGenBuffers(1, &m_SphereBuffer);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_SphereBuffer);

    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        spheres.size() * sizeof(GPUSphere),
        spheres.data(),
        GL_DYNAMIC_DRAW
    );

    glBindBufferBase(
        GL_SHADER_STORAGE_BUFFER,
        1,
        m_SphereBuffer
    );

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void ComputeRenderer::SetScene(const Scene& scene)
{
    const std::vector<Sphere>& cpuSpheres = scene.GetSpheres();

    std::vector<GPUSphere> gpuSpheres;
    gpuSpheres.reserve(cpuSpheres.size());

    for (const Sphere& sphere : cpuSpheres)
    {
        GPUSphere gpuSphere;

        gpuSphere.centerRadius = glm::vec4(
            sphere.x,
            sphere.y,
            sphere.z,
            sphere.radius
        );

        gpuSphere.colorEmission = glm::vec4(
            sphere.Color.r,
            sphere.Color.g,
            sphere.Color.b,
            sphere.Emission
        );

        gpuSpheres.push_back(gpuSphere);
    }

    SetSpheres(gpuSpheres);
    SetBVH(scene.GetBVH());
}

void ComputeRenderer::SetBVH(const BVH& bvh)
{
    std::vector<GPUBVHNode> gpuNodes;
    gpuNodes.reserve(bvh.nodes.size());

    for (const BVHNode& node : bvh.nodes)
    {
        GPUBVHNode gpuNode;

        gpuNode.boundsMin = glm::vec4(
            node.bounds.min,
            0.0f
        );

        gpuNode.boundsMax = glm::vec4(
            node.bounds.max,
            0.0f
        );

        gpuNode.metadata = glm::ivec4(
            node.firstPrimIndex,
            node.primCount,
            0,
            0
        );

        gpuNodes.push_back(gpuNode);
    }

    m_BVHNodeCount = static_cast<GLuint>(gpuNodes.size());

    if (m_BVHBuffer == 0)
        glGenBuffers(1, &m_BVHBuffer);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_BVHBuffer);

    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        gpuNodes.size() * sizeof(GPUBVHNode),
        gpuNodes.data(),
        GL_DYNAMIC_DRAW
    );

    glBindBufferBase(
        GL_SHADER_STORAGE_BUFFER,
        2,
        m_BVHBuffer
    );

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void ComputeRenderer::SetCamera(const GPUCamera& camera)
{
    m_Camera = camera;

    if (m_CameraBuffer == 0)
        glGenBuffers(1, &m_CameraBuffer);

    glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBuffer);

    glBufferData(
        GL_UNIFORM_BUFFER,
        sizeof(GPUCamera),
        &m_Camera,
        GL_DYNAMIC_DRAW
    );

    glBindBufferBase(
        GL_UNIFORM_BUFFER,
        3,
        m_CameraBuffer
    );

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void ComputeRenderer::CreateOutputTexture()
{
    glGenTextures(1, &m_OutputTexture);

    glBindTexture(GL_TEXTURE_2D, m_OutputTexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexStorage2D(
        GL_TEXTURE_2D,
        1,
        GL_RGBA8,
        m_Width,
        m_Height
    );

    glBindTexture(GL_TEXTURE_2D, 0);
}

void ComputeRenderer::CreateOutputFramebuffer()
{
    glGenFramebuffers(1, &m_OutputFramebuffer);

    glBindFramebuffer(GL_FRAMEBUFFER, m_OutputFramebuffer);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_COLOR_ATTACHMENT0,
        GL_TEXTURE_2D,
        m_OutputTexture,
        0
    );

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        throw std::runtime_error("Compute output framebuffer is incomplete!");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
