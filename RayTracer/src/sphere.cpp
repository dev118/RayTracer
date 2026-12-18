#include "sphere.h"
#include "bvh.h"

//Sphere::Sphere() : x(0),y(0),z(0),radius(0),Color(0,0,0),Emission(0){}

glm::vec3 Sphere::position() const { return glm::vec3(x, y, z); }

AABB Sphere::getAABB() const {
	glm::vec3 min = { x - radius, y - radius, z - radius };
	glm::vec3 max = { x + radius, y + radius, z + radius };
	return { min, max };
}