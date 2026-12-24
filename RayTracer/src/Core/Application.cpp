#include "Application.h"

#include <glad/gl.h>

#include <stdexcept>
#include <string>

Application::Application() : 
	m_Window(WIDTH, HEIGHT, "Ray Tracer"),
	m_Camera(),
	m_CameraController(m_Window, m_Camera),
	m_Scene(200){

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		throw std::runtime_error("Failed to initialize GLAD");
	}

    m_ComputeRenderer = std::make_unique<ComputeRenderer>(
        "src/GPU/Shaders/test.comp",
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

        GPUCamera camera(m_Camera);        

        m_ComputeRenderer->SetCamera(camera);

        m_ComputeRenderer->Dispatch();

        m_ComputeRenderer->Present(windowWidth, windowHeight);

        m_Window.SwapBuffers();
    }
}