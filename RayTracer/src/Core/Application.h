#pragma once

#include <memory>

#include "Window.h"
#include "CameraController.h"

#include "../Renderer/Camera.h"
#include "../Renderer/ComputeRenderer.h"

#include "../RayTracer/Scene.h"


class Application
{
public:
    Application();
    ~Application() = default;

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run();

private:
    static constexpr int WIDTH = 1920;
    static constexpr int HEIGHT = 1080;

    // Window and camera
    Window m_Window;
    Camera m_Camera;
    CameraController m_CameraController;

    // Scene and ray tracer
    Scene m_Scene;

    // Created after OpenGL initialization
    std::unique_ptr<ComputeRenderer> m_ComputeRenderer;

    Camera::GPUData m_PreviousCameraData{};
    bool m_HasPreviousCameraData = false;
};
