#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
    Camera();

    void MoveForward(float amount);
    void MoveRight(float amount);
    void MoveUp(float amount);

    void Rotate(float yaw, float pitch);

    glm::vec3 GetPosition() const;
    glm::vec3 GetForward() const;
    glm::vec3 GetRight() const;
    glm::vec3 GetUp() const;

private:
    glm::vec3 m_Position;

    float m_Yaw = 0.0f;
    float m_Pitch = 0.0f;

    glm::vec3 m_Forward;
    glm::vec3 m_Right;
    glm::vec3 m_Up;

    void UpdateVectors();
};