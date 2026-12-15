#include "Camera.h"

Camera::Camera() : m_Position(0, 0, 5) {
	UpdateVectors();
}

void Camera::UpdateVectors() {

	m_Forward = unit_vector(vec3(
		std::sin(m_Yaw) * std::cos(m_Pitch),
		std::sin(m_Pitch),
		-std::cos(m_Yaw) * std::cos(m_Pitch)
	));

	m_Right = unit_vector(cross(m_Forward, vec3(0, 1, 0)));

	m_Up = unit_vector(cross(m_Right, m_Forward));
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

vec3 Camera::GetPosition() const {
	return m_Position;
}

vec3 Camera::GetForward() const {
	return m_Forward;
}

vec3 Camera::GetRight() const {
	return m_Right;
}

vec3 Camera::GetUp() const {
	return m_Up;
}