/*/ SUBSYSTEM:WINDOWS / ENTRY : mainCRTStartup*/


#include <iostream>
#include <vector>
#include <array>
#include <cstdint>
#include <cmath>
#include <random>
#include <algorithm>
#include <execution>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Core/Window.h"
#include "color.h"
#include "ray.h"
#include "vec3.h"
#include "bvh.h"
#include "Renderer/Camera.h"
#include "Renderer/Frame.h"
#include "Renderer/Renderer.h"

#include "RayTracer/RayTracer.h"

#include <sstream>
#include <iomanip>

int WIDTH = 1280;
int HEIGHT = 720;

// Camera state
Camera camera;

double mouseSensitivity = 0.005;
double cameraMoveSpeed = 3.0;

bool firstMouse = true;
bool dragging = false;

double lastMouseX = 0.0;
double lastMouseY = 0.0;



void MouseButtonCallback(
	GLFWwindow* window,
	int button,
	int action,
	int mods)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT) {
		dragging = (action == GLFW_PRESS);

		// Prevent a sudden jump when dragging starts.
		firstMouse = true;
	}
}

void CursorPositionCallback(
	GLFWwindow* window,
	double xpos,
	double ypos)
{
	if (!dragging)
		return;

	if (firstMouse) {
		lastMouseX = xpos;
		lastMouseY = ypos;
		firstMouse = false;
		return;
	}

	double dx = xpos - lastMouseX;
	double dy = ypos - lastMouseY;

	lastMouseX = xpos;
	lastMouseY = ypos;

	camera.Rotate(dx * mouseSensitivity, -dy * mouseSensitivity);
}

bool bvhEnabled = false;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (key == GLFW_KEY_ENTER && action == GLFW_PRESS) {
		bvhEnabled = !bvhEnabled;
		std::cout << "Bvh Enabled :" << bvhEnabled << std::endl;
	}
}

int main() {
	Window window(WIDTH, HEIGHT, "Ray Tracer");

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwSetKeyCallback(window.GetNativeWindow(), key_callback);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD\n";
		return -1;
	}

	Renderer renderer(WIDTH, HEIGHT);

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> udistrib(0.0f, 1.0f);
	std::uniform_real_distribution<float> distrib(-1.0f, 0.0f);

	std::vector<Sphere> spheres(200);

	

	float mult = 2;
	for (Sphere& sphere : spheres) {
		sphere.x = udistrib(gen)*10;
		sphere.y = udistrib(gen)*10;
		sphere.z = udistrib(gen)*10-5;
		sphere.radius = udistrib(gen)/2;
		sphere.Color = { udistrib(gen), udistrib(gen), udistrib(gen)};
		sphere.Emission = udistrib(gen);
	}

	spheres[0].x = -1;
	spheres[0].y = 0;
	spheres[0].z = -1.0f;
	spheres[0].radius = 0.5f;
	spheres[0].Color = {1,.5,0};
	spheres[0].Emission *= mult;

	spheres[1].x = 1;
	spheres[1].y = 0;
	spheres[1].z = -1.0f;
	spheres[1].radius = 0.5f;
	spheres[1].Color = {.5,0,1};
	spheres[1].Emission *= mult;

	std::cout << "Printing before sorting spheres :\n";
	for (int i = 0; i < spheres.size(); i++) {
		std::cout << "{" << spheres[i].position() << "}, ";
	}
	std::cout << "\n\n";

	BVH bvh(spheres);

	std::cout << "Printing after sorting spheres :\n";
	for (int i = 0; i < spheres.size(); i++) {
		std::cout << "{" << spheres[i].position() << "}, ";
	}
	std::cout << "\n\n";

	std::cout << "Printing nodes(" << bvh.nodes.size() << ") :\n";
	for (int i = 0; i < bvh.nodes.size(); i++) {
		std::cout << "{(" << bvh.nodes[i].bounds.min << "), (" << bvh.nodes[i].bounds.max << ")}, ";
	}
	std::cout << "\n\n";
	
	RayTracer rayTracer(spheres, bvh);


	//glfwSetKeyCallback(window, key_callback);
	glfwSetMouseButtonCallback(window.GetNativeWindow(), MouseButtonCallback);
	glfwSetCursorPosCallback(window.GetNativeWindow(), CursorPositionCallback);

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

		

		//glfwGetWindowSize(window, &width, &height);
		glfwPollEvents();

		Frame frame(WIDTH, HEIGHT);

		frame.clear_screen(0, 0, 0);


		//auto aspect_ratio = 16.0 / 9.0;
		int& image_width = WIDTH;

		// Calculate the image height, and ensure that it's at least 1.
		int& image_height = HEIGHT;/*int(image_width / aspect_ratio);*/
		image_height = (image_height < 1) ? 1 : image_height;

		double currentFrameTime = glfwGetTime();
		double deltaTime = currentFrameTime - previousFrameTime;
		previousFrameTime = currentFrameTime;


		// A = left, D = right.
		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_A) == GLFW_PRESS)
			camera.MoveRight(-cameraMoveSpeed * deltaTime);

		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_D) == GLFW_PRESS)
			camera.MoveRight(cameraMoveSpeed * deltaTime);

		// Optional: W = forward, S = backward.
		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_W) == GLFW_PRESS)
			camera.MoveForward(cameraMoveSpeed * deltaTime);

		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_S) == GLFW_PRESS)
			camera.MoveForward(-cameraMoveSpeed * deltaTime);

		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_E) == GLFW_PRESS)
			camera.MoveUp(cameraMoveSpeed * deltaTime);

		if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_Q) == GLFW_PRESS)
			camera.MoveUp(-cameraMoveSpeed * deltaTime);

		auto focal_length = 6.0f;
		auto viewport_height = 3.0;
		auto viewport_width = viewport_height * (double(image_width) / image_height);

		// Calculate the vectors across the horizontal and down the vertical viewport edges.

		auto viewport_u = viewport_width * camera.GetRight();
		auto viewport_v = viewport_height * camera.GetUp();


		// Calculate the horizontal and vertical delta vectors from pixel to pixel.
		auto pixel_delta_u = viewport_u / image_width;
		auto pixel_delta_v = viewport_v / image_height;

		// Calculate the location of the upper left pixel.
		auto viewport_lower_left = camera.GetPosition() +
			focal_length * camera.GetForward() - viewport_u / 2 - viewport_v / 2;

		auto pixel00_loc = viewport_lower_left + 0.5 * (pixel_delta_u + pixel_delta_v);




		std::vector<int> rows(HEIGHT);
		std::iota(rows.begin(), rows.end(), 0);

		std::vector<int> coloums(WIDTH);
		std::iota(coloums.begin(), coloums.end(), 0);

		/*std::vector<int> rows(1);
		std::iota(rows.begin(), rows.end(), 0);

		std::vector<int> coloums(1);
		std::iota(coloums.begin(), coloums.end(), 0);*/


		std::for_each(std::execution::par, rows.begin(), rows.end(), [&](const int& y) {
			std::for_each(std::execution::par, coloums.begin(), coloums.end(), [&](const int& x) {
				auto pixel_center = pixel00_loc + (x * pixel_delta_u) + (y * pixel_delta_v);
				auto ray_direction = pixel_center - camera.GetPosition();
				ray r(camera.GetPosition(), ray_direction);

				color pixel_color = rayTracer.Trace(r, bvhEnabled);

				frame.set_pixel(x, y, pixel_color[0]*255, pixel_color[1]*255, pixel_color[2]*255); 

				//frame.set_pixel(x, y, x*255/WIDTH, y*255/HEIGHT, 0);
			});
		});


		renderer.Render(frame);

		// Swap the window buffers to present your image to the screen
		window.SwapBuffers();
		

	}
	return 0;
};