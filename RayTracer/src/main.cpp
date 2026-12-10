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

#include "color.h"
#include "ray.h"
#include "vec3.h"
#include "bvh.h"

#include <sstream>
#include <iomanip>

int WIDTH = 1280;
int HEIGHT = 720;

// Camera state
point3 camera_center(0, 0, 5);

double cameraYaw = 0.0;
double cameraPitch = 0.0;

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

	cameraYaw += dx * mouseSensitivity;
	cameraPitch -= dy * mouseSensitivity;

	// Avoid flipping the camera upside down.
	cameraPitch = std::clamp(
		cameraPitch,
		-1.57079632679 + 0.01,
		1.57079632679 - 0.01
	);
}

bool bvhEnabled = false;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (key == GLFW_KEY_ENTER && action == GLFW_PRESS) {
		bvhEnabled = !bvhEnabled;
		std::cout << "Bvh Enabled :" << bvhEnabled << std::endl;
	}
}

//std::vector<uint32_t> pixel_buffer(WIDTH* HEIGHT, 0x000000FF);
//std::vector<uint32_t> pixelBuffer(WIDTH* HEIGHT);

	//pixelBuffer.reserve(WIDTH * HEIGHT);
struct Frame {

	std::vector<uint32_t> pixelBuffer;

	Frame(size_t size) : pixelBuffer(size) {}

	void set_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
			int index = y * WIDTH + x;
			// Pack into 32-bit RGBA integer
			pixelBuffer[index] = uint32_t(r) | uint32_t(g << 8) | uint32_t(b << 16) | uint32_t(255 << 24);
		}
	}

	void clear_screen(uint8_t r, uint8_t g, uint8_t b) {
		uint32_t color = uint32_t(r) | uint32_t(g << 8) | uint32_t(b << 16) | uint32_t(255 << 24); // RGBA pack
		std::fill(pixelBuffer.begin(), pixelBuffer.end(), color);
	}
};

double hit_sphere(Sphere sphere, const ray& r) {
	vec3 oc = sphere.position() - r.origin();
	auto a = r.direction().lengthSquared();
	auto h = dot(r.direction(), oc);
	auto c = oc.lengthSquared() - sphere.radius * sphere.radius;
	auto discriminant = h * h - a * c;

	if (discriminant < 0) {
		return -1.0;
	}
	else {
		return (h - std::sqrt(discriminant)) / a;
	}
}

constexpr int rayBounce = 1;

//for (int i = 0; i < rayBounce; ++i) {}


color ray_color(const std::vector<Sphere>& spheres,  BVH & bvh, ray& r) {
	color finalColor{ 1,1,1 };
	for (int i = 0; i < rayBounce + 1; i++) {
		float closestHit = std::numeric_limits<float>::max();
		//const Sphere* sphere = nullptr;

		int currentNode = 0;

		const Sphere* sphere = nullptr;

		if (bvhEnabled) {
			bool sphereFound = false;
			int boundingBoxHits = 0;
			while (!sphereFound) {
				sphere = bvh.searchIntersect(r.orig, r.dir, spheres, currentNode, boundingBoxHits);
				if (sphere) {
					double hitDistance = hit_sphere(*sphere, r);
					if ((hitDistance > 0.0) && (closestHit > hitDistance)) {
						closestHit = hitDistance;
						sphereFound = true;
						break;
					}
					else {
						sphere = nullptr;
						continue;
					}
				}
				break;
			}
		}
		else {
			for (const Sphere& selectedSphere : spheres) {
				double hitDistance = hit_sphere(selectedSphere, r);
				if ((hitDistance > 0.0) && (closestHit > hitDistance)) {
					closestHit = hitDistance;
					sphere = &selectedSphere;
				}
			}
		}

		if (sphere) {
			vec3 N = unit_vector(r.at(closestHit) - sphere->position());
			//double shade = std::max(dot(N, r.dir), double(0));
			//double shade = dot(N, r.dir);
			r.orig = r.at(closestHit);
			r.dir = r.dir - (dot(r.dir, N) * N * 2);
			color Color = sphere->Color;
			//color Color = { 1,1,1 };
			double shade = std::max(dot(N, unit_vector(vec3(1, 1, 1))), double(0));
			if (sphere->Emission > 1) {
				finalColor = finalColor * sphere->Emission * Color;
				break;
			}
			finalColor = finalColor*Color;
			continue;
		}

		vec3 unit_direction = unit_vector(r.direction());
		auto a = 0.5 * (unit_direction.y() + 1.0);
		finalColor = finalColor*((1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		//finalColor = 1 * (color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		/*finalColor *= 0.2;*/
		break;
	}
	return finalColor.clip(0,1);
}


int main() {

	if (!glfwInit()) {
		std::cout << "GLFW failed to initialize!\n";
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Ray Tracer", nullptr, nullptr);

	if (!window) {
		std::cerr << "Failed to create GLFW window\n";
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	glfwSetKeyCallback(window, key_callback);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD\n";
		return -1;
	}

	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	// Set texture filtering to NEAREST so individual pixels look perfectly sharp
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Create a Framebuffer Object to easily blit (copy) our texture onto the screen frame
	GLuint fboID;
	glGenFramebuffers(1, &fboID);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, fboID);
	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureID, 0);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);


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
	



	//glfwSetKeyCallback(window, key_callback);
	glfwSetMouseButtonCallback(window, MouseButtonCallback);
	glfwSetCursorPosCallback(window, CursorPositionCallback);

    // Render
	double previousFrameTime = glfwGetTime();

	double fpsTimer = glfwGetTime();
	int frameCount = 0;
	int fps = 0;

	while (!glfwWindowShouldClose(window)) {
		frameCount++;

		double currentTime = glfwGetTime();

		if (currentTime - fpsTimer >= 1.0)
		{
			fps = frameCount;
			frameCount = 0;
			fpsTimer = currentTime;

			std::string title = "Ray Tracer | FPS: " + std::to_string(fps);
			glfwSetWindowTitle(window, title.c_str());
		}
		
		glfwGetWindowSize(window, &WIDTH, &HEIGHT);

		

		//glfwGetWindowSize(window, &width, &height);
		glfwPollEvents();

		Frame frame(WIDTH * HEIGHT);

		frame.clear_screen(0, 0, 0);


		//auto aspect_ratio = 16.0 / 9.0;
		int& image_width = WIDTH;

		// Calculate the image height, and ensure that it's at least 1.
		int& image_height = HEIGHT;/*int(image_width / aspect_ratio);*/
		image_height = (image_height < 1) ? 1 : image_height;

		double currentFrameTime = glfwGetTime();
		double deltaTime = currentFrameTime - previousFrameTime;
		previousFrameTime = currentFrameTime;

		
		
		// camera

		auto cosYaw = std::cos(cameraYaw);
		auto sinYaw = std::sin(cameraYaw);
		auto cosPitch = std::cos(cameraPitch);
		auto sinPitch = std::sin(cameraPitch);

		// Direction the camera looks.
		vec3 cameraForward(
			sinYaw * cosPitch,
			sinPitch,
			-cosYaw * cosPitch
		);

		// Camera's horizontal direction.
		vec3 cameraRight(
			cosYaw,
			0.0,
			sinYaw
		);

		// Camera's vertical direction.
		vec3 cameraUp = cross(cameraRight, cameraForward);

		// A = left, D = right.
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
			camera_center -= cameraMoveSpeed * deltaTime * cameraRight;

		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
			camera_center += cameraMoveSpeed * deltaTime * cameraRight;

		// Optional: W = forward, S = backward.
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
			camera_center += cameraMoveSpeed * deltaTime * cameraForward;

		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
			camera_center -= cameraMoveSpeed * deltaTime * cameraForward;

		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
			camera_center += cameraMoveSpeed * deltaTime * cameraUp;

		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
			camera_center -= cameraMoveSpeed * deltaTime * cameraUp;

		auto focal_length = 6.0f;
		auto viewport_height = 3.0;
		auto viewport_width = viewport_height * (double(image_width) / image_height);

		// Calculate the vectors across the horizontal and down the vertical viewport edges.

		auto viewport_u = viewport_width * cameraRight;
		auto viewport_v = viewport_height * cameraUp;


		// Calculate the horizontal and vertical delta vectors from pixel to pixel.
		auto pixel_delta_u = viewport_u / image_width;
		auto pixel_delta_v = viewport_v / image_height;

		// Calculate the location of the upper left pixel.
		auto viewport_lower_left = camera_center +
			focal_length * cameraForward - viewport_u / 2 - viewport_v / 2;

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
				auto ray_direction = pixel_center - camera_center;
				ray r(camera_center, ray_direction);

				color pixel_color = ray_color(spheres, bvh, r);

				frame.set_pixel(x, y, pixel_color[0]*255, pixel_color[1]*255, pixel_color[2]*255); 

				//frame.set_pixel(x, y, x*255/WIDTH, y*255/HEIGHT, 0);
			});
		});


		glBindTexture(GL_TEXTURE_2D, textureID);

		// Upload the raw data inside std::vector straight to GPU texture memory
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, WIDTH, HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, frame.pixelBuffer.data());

		// Blit (copy) the texture directly into the window's main backbuffer
		glBindFramebuffer(GL_READ_FRAMEBUFFER, fboID);
		glBlitFramebuffer(0, 0, WIDTH, HEIGHT, 0, 0, WIDTH, HEIGHT, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

		// Swap the window buffers to present your image to the screen
		glfwSwapBuffers(window);
		

	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
};