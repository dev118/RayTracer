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

	// Renderer uses OpenGL, so create it only after GLAD.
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

        // Create the frame.
        Frame frame(width, height);
        frame.clear_screen(0, 0, 0);

        // Ray trace the scene.
        m_RayTracer.Render(frame, m_Camera);

        // Display the frame.
        m_Renderer->Render(frame);

        m_Window.SwapBuffers();
    }
}