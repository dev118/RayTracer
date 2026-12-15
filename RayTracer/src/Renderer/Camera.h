#pragma once

#include "../vec3.h"

class Camera
{
public:
    Camera();

    void MoveForward(float amount);
    void MoveRight(float amount);
    void MoveUp(float amount);

    void Rotate(float yaw, float pitch);

    vec3 GetPosition() const;
    vec3 GetForward() const;
    vec3 GetRight() const;
    vec3 GetUp() const;

private:
    vec3 m_Position;

    float m_Yaw = 0.0f;
    float m_Pitch = 0.0f;

    vec3 m_Forward;
    vec3 m_Right;
    vec3 m_Up;

    void UpdateVectors();
};