/*/ SUBSYSTEM:WINDOWS / ENTRY : mainCRTStartup*/

#include "Core/Window.h"

#include "Renderer/Camera.h"
#include "Renderer/CameraController.h"
#include "Renderer/Frame.h"
#include "Renderer/Renderer.h"

#include "RayTracer/RayTracer.h"
#include "RayTracer/Scene.h"

int WIDTH = 1280;
int HEIGHT = 720;

int main() {
	Window window(WIDTH, HEIGHT, "Ray Tracer");
	//Window window1(WIDTH, HEIGHT, "Ray Tracer");

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD\n";
		return -1;
	}

	Camera camera;

	CameraController cameraController(window, camera);

	Renderer renderer(WIDTH, HEIGHT);

	Scene scene(200);
	
	RayTracer rayTracer(scene.GetSpheres(), scene.GetBVH());

    // Render
	double previousFrameTime = glfwGetTime();

	double fpsTimer = glfwGetTime();
	int frameCount = 0;
	int fps = 0;

	while (!window.ShouldClose()) {
		frameCount++;

		double currentTime = glfwGetTime();

		if (currentTime - fpsTimer >= 1.0)
		{
			fps = frameCount;
			frameCount = 0;
			fpsTimer = currentTime;

			std::string title = "Ray Tracer | FPS: " + std::to_string(fps);
			window.SetTitle(title);
		}
		
		glfwGetWindowSize(window.GetNativeWindow(), &WIDTH, &HEIGHT);

		glfwPollEvents();

		double currentFrameTime = glfwGetTime();
		double deltaTime = currentFrameTime - previousFrameTime;
		previousFrameTime = currentFrameTime;

		cameraController.Update(deltaTime);

		Frame frame(WIDTH, HEIGHT);

		frame.clear_screen(0, 0, 0);

		rayTracer.Render(frame, camera);

		renderer.Render(frame);

		// Swap the window buffers to present your image to the screen
		window.SwapBuffers();
		

	}
	return 0;
};