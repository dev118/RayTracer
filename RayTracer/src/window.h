#pragma once

#include <GLFW/glfw3.h>
#include <string>

class Window {
public:
	Window(int width, int height, const char* title);
	~Window();

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	bool ShouldClose() const;

	void PollEvents();
	void SwapBuffers();

	void SetTitle(const char* title);
	void SetTitle(const std::string& title);

	GLFWwindow* GetNativeWindow() const;
private:
	GLFWwindow* m_Window = nullptr;
};