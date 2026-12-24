
#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
    struct alignas(16) GPUData
    {
        glm::vec4 position;
        glm::vec4 forward;
        glm::vec4 right;
        glm::vec4 up;

        float focalLength;
        float viewportHeight;
        float padding[2] = {};
    };

    static_assert(sizeof(GPUData) == 80);

    Camera();

    void MoveForward(float amount);
    void MoveRight(float amount);
    void MoveUp(float amount);

    void Rotate(float yaw, float pitch);

    glm::vec3 GetPosition() const;
    glm::vec3 GetForward() const;
    glm::vec3 GetRight() const;
    glm::vec3 GetUp() const;

    GPUData GetGPUData() const;

private:
    glm::vec3 m_Position;

    float m_Yaw = 0.0f;
    float m_Pitch = 0.0f;

    glm::vec3 m_Forward;
    glm::vec3 m_Right;
    glm::vec3 m_Up;

    float m_FocalLength = 5.0f;
    float m_ViewportHeight = 3.0f;

    void UpdateVectors();
};