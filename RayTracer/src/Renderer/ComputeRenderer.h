#pragma once

#include "../RayTracer/Scene.h"
#include "../Renderer/Camera.h"
#include "Shader.h"

#include <glad/gl.h>

#include <string>
#include <glm/vec4.hpp>
#include <vector>

struct alignas(16) GPUSphere
{
    glm::vec4 centerRadius;
    glm::vec4 colorEmission;
};

static_assert(sizeof(GPUSphere) == 32);


struct GPUCamera
{
    glm::vec4 position;
    glm::vec4 forward;
    glm::vec4 right;
    glm::vec4 up;

    float focalLength;
    float viewportHeight;
    float padding[2];

    GPUCamera() = default;
    GPUCamera(const Camera& camera);
};

static_assert(sizeof(GPUCamera) == 80);



class ComputeRenderer
{
public:
    explicit ComputeRenderer(const std::string& shaderPath, int width, int height);
    ~ComputeRenderer();

    ComputeRenderer(const ComputeRenderer&) = delete;
    ComputeRenderer& operator=(const ComputeRenderer&) = delete;

    void Dispatch();
    void Present(int windowWidth, int windowHeight);
    void SetSpheres(const std::vector<GPUSphere>& spheres);
    void SetScene(const Scene& scene);
    void SetBVH(const BVH& bvh);
    void SetCamera(const GPUCamera& camera);

private:
    Shader m_Shader;
    GLuint m_OutputTexture = 0;
    GLuint m_OutputFramebuffer = 0;
    GLuint m_SphereBuffer = 0;
    GLuint m_SphereCount = 0;
    GLuint m_BVHBuffer = 0;
    GLuint m_BVHNodeCount = 0;
    GLuint m_CameraBuffer = 0;
    GPUCamera m_Camera;

    int m_Width = 0;
    int m_Height = 0;

    void CreateOutputTexture();
    void CreateOutputFramebuffer();
};
