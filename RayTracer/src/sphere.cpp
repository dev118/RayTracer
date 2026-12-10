#include "sphere.h"
#include "bvh.h"

vec3 Sphere::position() const { return vec3(x, y, z); }

AABB Sphere::getAABB() const {
	vec3 min = { x - radius, y - radius, z - radius };
	vec3 max = { x + radius, y + radius, z + radius };
	return { min, max };
}