#include "CameraController.h"

CameraController::CameraController(Window& window, Camera& camera, double moveSpeed, double mouseSensitivity) :
	m_Window(window), m_Camera(camera), m_MoveSpeed(moveSpeed), m_MouseSensitivity(mouseSensitivity) {

    glfwSetWindowUserPointer(m_Window.GetNativeWindow(), this);

    glfwSetMouseButtonCallback(
        m_Window.GetNativeWindow(),
        MouseButtonCallback
    );

    glfwSetCursorPosCallback(
        m_Window.GetNativeWindow(),
        CursorPositionCallback
    );
}

CameraController::~CameraController() {
    glfwSetMouseButtonCallback( m_Window.GetNativeWindow(), nullptr);
    glfwSetCursorPosCallback( m_Window.GetNativeWindow(), nullptr);
    glfwSetWindowUserPointer( m_Window.GetNativeWindow(), nullptr);
}

void CameraController::Update(double deltaTime)
{
    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_A) == GLFW_PRESS)
        m_Camera.MoveRight(-m_MoveSpeed * deltaTime);

    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_D) == GLFW_PRESS)
        m_Camera.MoveRight(m_MoveSpeed * deltaTime);

    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_W) == GLFW_PRESS)
        m_Camera.MoveForward(m_MoveSpeed * deltaTime);

    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_S) == GLFW_PRESS)
        m_Camera.MoveForward(-m_MoveSpeed * deltaTime);

    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_E) == GLFW_PRESS)
        m_Camera.MoveUp(m_MoveSpeed * deltaTime);

    if (glfwGetKey( m_Window.GetNativeWindow(), GLFW_KEY_Q) == GLFW_PRESS)
        m_Camera.MoveUp(-m_MoveSpeed * deltaTime);
}

void CameraController::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods){
    auto* controller = static_cast<CameraController*>(glfwGetWindowUserPointer(window));

    if (controller)
        controller->OnMouseButton(button, action);
}

void CameraController::CursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    auto* controller = static_cast<CameraController*>(glfwGetWindowUserPointer(window));

    if (controller)
        controller->OnCursorPosition(xpos, ypos);
}

void CameraController::OnMouseButton(int button, int action){
    if (button == GLFW_MOUSE_BUTTON_LEFT){

        m_Dragging = (action == GLFW_PRESS);

        // Avoid a sudden jump when dragging starts.
        m_FirstMouse = true;
    }
}

void CameraController::OnCursorPosition(double xpos, double ypos){
    if (!m_Dragging) return;

    if (m_FirstMouse){
        m_LastMouseX = xpos;
        m_LastMouseY = ypos;
        m_FirstMouse = false;
        return;
    }

    double dx = xpos - m_LastMouseX;
    double dy = ypos - m_LastMouseY;

    m_LastMouseX = xpos;
    m_LastMouseY = ypos;

    m_Camera.Rotate(dx * m_MouseSensitivity, -dy * m_MouseSensitivity);
}