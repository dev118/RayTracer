#include "Application.h"

#include <glad/gl.h>

#include <iostream>
#include <stdexcept>
#include <string>

Application::Application() : 
	m_Window(WIDTH, HEIGHT, "Ray Tracer"),
	m_Camera(),
	m_CameraController(m_Window, m_Camera),
	m_Scene(200),
	m_RayTracer(m_Scene.GetSpheres(), m_Scene.GetBVH()){

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		throw std::runtime_error("Failed to initialize GLAD");
	}

    m_ComputeRenderer = std::make_unique<ComputeRenderer>(
        "src/GPU/Shaders/test.comp",
        WIDTH,
        HEIGHT
    );

    

	m_Renderer = std::make_unique<Renderer>(WIDTH, HEIGHT);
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

        int width = WIDTH;
        int height = HEIGHT;

        glfwGetWindowSize(m_Window.GetNativeWindow(), &width, &height);

        //// Create the frame.
        //Frame frame(width, height);
        //frame.clear_screen(0, 0, 0);

        //// Ray trace the scene.
        //m_RayTracer.Render(frame, m_Camera);

        //// Display the frame.
        //m_Renderer->Render(frame);

        int windowWidth, windowHeight;

        glfwGetFramebufferSize(
            m_Window.GetNativeWindow(),
            &windowWidth,
            &windowHeight
        );

        GPUCamera camera{};

        camera.position = glm::vec4(m_Camera.GetPosition(), 1.0f);

        camera.forward = glm::vec4(m_Camera.GetForward(), 0.0f);
        camera.right = glm::vec4(m_Camera.GetRight(), 0.0f);
        camera.up = glm::vec4(m_Camera.GetUp(), 0.0f);

        camera.focalLength = 5.0f;
        camera.viewportHeight = 3.0f;

        m_ComputeRenderer->SetScene(m_Scene);

        m_ComputeRenderer->SetCamera(camera);

        m_ComputeRenderer->Dispatch();

        m_ComputeRenderer->Present(windowWidth, windowHeight);

        m_Window.SwapBuffers();
    }
}