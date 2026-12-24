#include "sphere.h"
#include "bvh.h"

glm::vec3 Sphere::position() const
{
    return glm::vec3(centerRadius);
}

AABB Sphere::getAABB() const
{
    glm::vec3 center = position();

    glm::vec3 radius(centerRadius.w);

    return {
        center - radius,
        center + radius
    };
}