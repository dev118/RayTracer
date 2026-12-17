#include "Window.h"

#include <stdexcept>

Window::Window(int width, int height, const char* title) {
	if (!glfwInit()) {
		throw std::runtime_error("GLFW failed to initialize!");
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);

	if (!m_Window) {
		glfwTerminate();
		throw std::runtime_error("failed to create GLFW Window!");
	}

	glfwMakeContextCurrent(m_Window);

}

Window::~Window() {
	if (m_Window) {
		glfwDestroyWindow(m_Window);
	}
	glfwTerminate();
}

bool Window::ShouldClose() const{
	return glfwWindowShouldClose(m_Window);
}

void Window::PollEvents() {
	glfwPollEvents();
}

void Window::SwapBuffers() {
	glfwSwapBuffers(m_Window);
}

void Window::SetTitle(const char* title) {
	glfwSetWindowTitle(m_Window, title);
}

void Window::SetTitle(const std::string& title) {
	SetTitle(title.c_str());
}

GLFWwindow* Window::GetNativeWindow() const {
	return m_Window;
}