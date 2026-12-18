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




struct BVHNode {
	AABB bounds;
	int firstPrimIndex = 0; // If leaf, index into the sphere array
	int primCount = 0;       // If > 0, this is a leaf node

	inline bool isLeaf() const;

	inline bool rayIntersect(glm::vec3 rayOrigin, glm::vec3 invDir) const;
};

struct BVH {
	std::vector<BVHNode> nodes;

	BVH(std::vector<Sphere>& spheres);

	const Sphere* searchIntersect(glm::vec3 rayOrigin, glm::vec3 invDir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const;

private:
	void sortRecursive(std::vector<Sphere>& spheres, int start, int end, int recurCount);

};

