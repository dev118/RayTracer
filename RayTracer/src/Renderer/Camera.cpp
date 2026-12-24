#include "Camera.h"

Camera::Camera() : m_Position(0, 0, 5) {
	UpdateVectors();
}

void Camera::UpdateVectors() {

	m_Forward = glm::normalize(glm::vec3(
		std::sin(m_Yaw) * std::cos(m_Pitch),
		std::sin(m_Pitch),
		-std::cos(m_Yaw) * std::cos(m_Pitch)
	));

	m_Right = glm::normalize(cross(m_Forward, glm::vec3(0, 1, 0)));

	m_Up = glm::normalize(cross(m_Right, m_Forward));
}

void Camera::MoveForward(float amount) {
	m_Position += m_Forward * amount;
}
void Camera::MoveRight(float amount) {
	m_Position += m_Right * amount;
}
void Camera::MoveUp(float amount) {
	m_Position += m_Up * amount;
}

void Camera::Rotate(float yaw, float pitch) {
	m_Yaw += yaw;
	m_Pitch += pitch;

	constexpr float limit = 1.55334f;

	if (m_Pitch > limit)
		m_Pitch = limit;

	if (m_Pitch < -limit)
		m_Pitch = -limit;

	UpdateVectors();
}

glm::vec3 Camera::GetPosition() const {
	return m_Position;
}

glm::vec3 Camera::GetForward() const {
	return m_Forward;
}

glm::vec3 Camera::GetRight() const {
	return m_Right;
}

glm::vec3 Camera::GetUp() const {
	return m_Up;
}

Camera::GPUData Camera::GetGPUData() const
{
	GPUData data{};

	data.position = glm::vec4(m_Position, 1.0f);
	data.forward = glm::vec4(m_Forward, 0.0f);
	data.right = glm::vec4(m_Right, 0.0f);
	data.up = glm::vec4(m_Up, 0.0f);

	data.focalLength = m_FocalLength;
	data.viewportHeight = m_ViewportHeight;

	return data;
}