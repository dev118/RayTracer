#pragma once

#include <memory>

#include "Window.h"

#include "../Renderer/Camera.h"
#include "../Renderer/CameraController.h"
#include "../Renderer/Renderer.h"

#include "../RayTracer/Scene.h"
#include "../RayTracer/RayTracer.h"

#include "../GPU/ComputeRenderer.h"

class Application
{
public:
    Application();
    ~Application() = default;

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run();

private:
    static constexpr int WIDTH = 1280;
    static constexpr int HEIGHT = 720;

    // Window and camera
    Window m_Window;
    Camera m_Camera;
    CameraController m_CameraController;

    // Scene and ray tracer
    Scene m_Scene;
    RayTracer m_RayTracer;

    // Created after OpenGL initialization
    std::unique_ptr<Renderer> m_Renderer;
    std::unique_ptr<ComputeRenderer> m_ComputeRenderer;
};
