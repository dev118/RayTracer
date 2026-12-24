#pragma once

#include <glm/glm.hpp>

struct AABB;

struct alignas(16) Sphere
{
    // xyz = center, w = radius
    glm::vec4 centerRadius;

    // rgb = color, w = emission
    glm::vec4 colorEmission;

    glm::vec3 position() const;

    AABB getAABB() const;
};

static_assert(sizeof(Sphere) == 32);
static_assert(alignof(Sphere) == 16);