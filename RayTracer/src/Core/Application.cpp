#include "Application.h"

#include <glad/gl.h>

#include <stdexcept>
#include <string>
#include <cstring>
#include <filesystem>

Application::Application() :
    m_Window(WIDTH, HEIGHT, "Ray Tracer"),
    m_Camera(),
    m_CameraController(m_Window, m_Camera),
    m_Scene(200) {

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    const std::filesystem::path shaderPath =
        std::filesystem::path(RAYTRACER_ASSET_DIR) / "Shaders" / "RayTracer.comp";

    m_ComputeRenderer = std::make_unique<ComputeRenderer>(
        shaderPath.string(),
        WIDTH,
        HEIGHT
    );

    m_ComputeRenderer->SetScene(m_Scene);
}

void Application::Run()
{
    double previousFrameTime = glfwGetTime();

    double fpsTimer = glfwGetTime();
    int frameCount = 0;

    while (!m_Window.ShouldClose())
    {
        frameCount++;

        double currentTime = glfwGetTime();

        // Update FPS once per second.
        if (currentTime - fpsTimer >= 1.0)
        {
            std::string title =
                "Ray Tracer | FPS: " + std::to_string(frameCount);

            m_Window.SetTitle(title);

            frameCount = 0;
            fpsTimer = currentTime;
        }

        m_Window.PollEvents();

        double currentFrameTime = glfwGetTime();
        double deltaTime = currentFrameTime - previousFrameTime;

        previousFrameTime = currentFrameTime;

        // Update camera input.
        m_CameraController.Update(deltaTime);

        int windowWidth, windowHeight;

        glfwGetFramebufferSize(
            m_Window.GetNativeWindow(),
            &windowWidth,
            &windowHeight
        );

        Camera::GPUData currentCameraData = m_Camera.GetGPUData();

        if (!m_HasPreviousCameraData || std::memcmp(&currentCameraData, &m_PreviousCameraData, sizeof(Camera::GPUData)) != 0)
        {
            m_ComputeRenderer->ResetAccumulation();

            m_PreviousCameraData = currentCameraData;
            m_HasPreviousCameraData = true;
        }

        m_ComputeRenderer->SetCamera(m_Camera);
        m_ComputeRenderer->Dispatch();

        m_ComputeRenderer->Present(windowWidth, windowHeight);

        m_Window.SwapBuffers();
    }
}
