#pragma once

#include <vector>

#include <glm/glm.hpp>
#include "sphere.h"

struct AABB {
	glm::vec3 min{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
	glm::vec3 max{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };

	AABB() {}

	AABB(glm::vec3 MIN, glm::vec3 MAX);

	void grow(const AABB& box);

	int longestAxis() const;

	glm::vec3 center() const;
};




struct alignas(16) BVHNode
{
	glm::vec4 boundsMin;
	glm::vec4 boundsMax;

	// x = firstPrimIndex
	// y = primCount
	// z, w = unused
	glm::ivec4 metadata;

	bool isLeaf() const
	{
		return metadata.y > 0;
	}
};

static_assert(sizeof(BVHNode) == 48);
static_assert(alignof(BVHNode) == 16);



struct BVH {
	std::vector<BVHNode> nodes;

	BVH(std::vector<Sphere>& spheres);

	/*const Sphere* searchIntersect(glm::vec3 rayOrigin, glm::vec3 invDir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const;*/

private:
	void sortRecursive(std::vector<Sphere>& spheres, int start, int end, int recurCount);

};

