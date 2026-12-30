#include "ComputeRenderer.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

GPUCamera::GPUCamera(const Camera& camera)
    : position(glm::vec4(camera.GetPosition(), 1.0f)),
    forward(glm::vec4(camera.GetForward(), 0.0f)),
    right(glm::vec4(camera.GetRight(), 0.0f)),
    up(glm::vec4(camera.GetUp(), 0.0f)),
    focalLength(5.0f),
    viewportHeight(3.0f),
    padding(0.0f, 0.0f)
{
}

ComputeRenderer::ComputeRenderer(const std::string& shaderPath, int width, int height)
    :m_Shader(shaderPath), m_Width(width), m_Height(height)
{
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
}

void ComputeRenderer::Dispatch()
{
    glUseProgram(m_Shader.GetProgram());

    GLint sphereCountLocation =
        glGetUniformLocation(m_Shader.GetProgram(), "sphereCount");

    glUniform1ui(sphereCountLocation, m_SphereCount);

    GLint nodeCountLocation =
        glGetUniformLocation(m_Shader.GetProgram(), "nodeCount");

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

void ComputeRenderer::SetSpheres(const std::vector<Sphere>& spheres)
{
    m_SphereCount = static_cast<GLuint>(spheres.size());

    if (m_SphereBuffer == 0)
        glGenBuffers(1, &m_SphereBuffer);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_SphereBuffer);

    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        spheres.size() * sizeof(Sphere),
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

    std::vector<Sphere> gpuSpheres;
    gpuSpheres.reserve(cpuSpheres.size());

    for (const Sphere& sphere : cpuSpheres)
    {
        Sphere gpuSphere{};

        gpuSphere.centerRadius = sphere.centerRadius;

        gpuSphere.colorEmission = sphere.colorEmission;

        gpuSpheres.push_back(gpuSphere);
    }

    SetSpheres(gpuSpheres);
    SetBVH(scene.GetBVH());
}

void ComputeRenderer::SetBVH(const BVH& bvh)
{
    m_BVHNodeCount = static_cast<GLuint>(bvh.nodes.size());

    if (m_BVHBuffer == 0)
        glGenBuffers(1, &m_BVHBuffer);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_BVHBuffer);

    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        bvh.nodes.size() * sizeof(BVHNode),
        bvh.nodes.data(),
        GL_STATIC_DRAW
    );

    glBindBufferBase(
        GL_SHADER_STORAGE_BUFFER,
        2,
        m_BVHBuffer
    );

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

//void ComputeRenderer::SetCamera(const GPUCamera& camera)
//{
//    m_Camera = camera;
//
//    if (m_CameraBuffer == 0)
//        glGenBuffers(1, &m_CameraBuffer);
//
//    glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBuffer);
//
//    glBufferData(
//        GL_UNIFORM_BUFFER,
//        sizeof(GPUCamera),
//        &m_Camera,
//        GL_DYNAMIC_DRAW
//    );
//
//    glBindBufferBase(
//        GL_UNIFORM_BUFFER,
//        3,
//        m_CameraBuffer
//    );
//
//    glBindBuffer(GL_UNIFORM_BUFFER, 0);
//}

void ComputeRenderer::SetCamera(const Camera& camera)
{
    m_Camera = camera.GetGPUData();

    if (m_CameraBuffer == 0)
        glGenBuffers(1, &m_CameraBuffer);

    glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBuffer);

    glBufferData(
        GL_UNIFORM_BUFFER,
        sizeof(Camera::GPUData),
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
