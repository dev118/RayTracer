#pragma once

#include "../RayTracer/Scene.h"
#include "../Renderer/Camera.h"

#include "../RayTracer/Sphere.h"
#include "Shader.h"

#include <glad/gl.h>

#include <string>
#include <glm/vec4.hpp>
#include <vector>
#include <random>
#include <cstdint>



class ComputeRenderer
{
public:
    explicit ComputeRenderer(const std::string& shaderPath, int width, int height);
    ~ComputeRenderer();

    ComputeRenderer(const ComputeRenderer&) = delete;
    ComputeRenderer& operator=(const ComputeRenderer&) = delete;

    void Dispatch();
    void Present(int windowWidth, int windowHeight);
    void SetSpheres(const std::vector<Sphere>& spheres);
    void SetScene(const Scene& scene);
    void SetBVH(const BVH& bvh);
    void SetCamera(const Camera& camera);
    void ResetAccumulation();

private:
    Shader m_Shader;
    GLuint m_OutputTexture = 0;
    GLuint m_OutputFramebuffer = 0;
    GLuint m_SphereBuffer = 0;
    GLuint m_SphereCount = 0;
    GLuint m_BVHBuffer = 0;
    GLuint m_BVHNodeCount = 0;
    GLuint m_CameraBuffer = 0;
    Camera::GPUData m_Camera;
    std::mt19937 m_RandomEngine{ std::random_device{}() };
    std::uniform_int_distribution<GLuint> m_SeedDistribution;
    GLuint m_SampleCount = 0;

    int m_Width = 0;
    int m_Height = 0;

    void CreateOutputTexture();
    void CreateOutputFramebuffer();
};
