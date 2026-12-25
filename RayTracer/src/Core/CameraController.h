#pragma once

#include <GLFW/glfw3.h>

#include "../Renderer/Camera.h"
#include "../Core/Window.h"

class CameraController {
public:
	CameraController() = delete;
	CameraController(Window& window, Camera& camera, double moveSpeed = 3.0, double mouseSensitivity = 0.005);
	~CameraController();

	CameraController(const CameraController&) = delete;
	CameraController& operator=(const CameraController&) = delete;

	void Update(double deltaTime);
private:
	Window& m_Window;
	Camera& m_Camera;

	double m_MoveSpeed;
	double m_MouseSensitivity;

	bool m_Dragging = false;
	bool m_FirstMouse = true;

	double m_LastMouseX = 0.0;
	double m_LastMouseY = 0.0;

	static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

	static void CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);

	void OnMouseButton(int button, int action);
	void OnCursorPosition(double xpos, double ypos);
};