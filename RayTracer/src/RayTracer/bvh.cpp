#include "bvh.h"

#include <algorithm>

AABB::AABB(glm::vec3 MIN, glm::vec3 MAX) : min(MIN), max(MAX) {}

void AABB::grow(const AABB& box) {
	min[0] = std::min(min[0], box.min[0]);
	min[1] = std::min(min[1], box.min[1]);
	min[2] = std::min(min[2], box.min[2]);
	max[0] = std::max(max[0], box.max[0]);
	max[1] = std::max(max[1], box.max[1]);
	max[2] = std::max(max[2], box.max[2]);
}

int AABB::longestAxis() const {
	float dx = max[0] - min[0];
	float dy = max[1] - min[1];
	float dz = max[2] - min[2];
	if (dx > dy && dx > dz) return 0;
	return (dy > dz) ? 1 : 2;
}

glm::vec3 AABB::center() const {
	return (min + max) / 2.0f;
}




inline bool BVHNode::isLeaf() const { return primCount > 0; }

inline bool BVHNode::rayIntersect(glm::vec3 rayOrigin, glm::vec3 rayDir) const
{
	float tEnter = -std::numeric_limits<float>::infinity();
	float tExit = std::numeric_limits<float>::infinity();

	for (int axis = 0; axis < 3; ++axis)
	{
		float origin = rayOrigin[axis];
		float direction = rayDir[axis];

		float boxMin = bounds.min[axis];
		float boxMax = bounds.max[axis];

		// Ray is parallel to this axis.
		if (std::abs(direction) < 1e-8f)
		{
			// Parallel and outside the slab: no intersection.
			if (origin < boxMin || origin > boxMax)
				return false;

			// Parallel and inside: this axis doesn't restrict t.
			continue;
		}

		float t0 = (boxMin - origin) / direction;
		float t1 = (boxMax - origin) / direction;

		if (t0 > t1)
			std::swap(t0, t1);

		tEnter = std::max(tEnter, t0);
		tExit = std::min(tExit, t1);

		if (tEnter > tExit)
			return false;
	}

	return tExit >= 0.0f;
}


BVH::BVH(std::vector<Sphere>& spheres) : nodes(2 * spheres.size() - 1) {
	sortRecursive(spheres, 0, spheres.size(), 0);
}

const Sphere* BVH::searchIntersect(glm::vec3 rayOrigin, glm::vec3 Dir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const {
	while (currentNode >= 0 && currentNode < nodes.size()) {
		if (nodes[currentNode].rayIntersect(rayOrigin, Dir)) {
			boundingBoxHits++;
			if (nodes[currentNode].isLeaf()) {
				const Sphere* sphere = &spheres[nodes[currentNode].firstPrimIndex];
				int node = currentNode + 2;

				while (!(node % 2)) {
					node = node / 2;
				}
				currentNode = node - 1;

				if (currentNode == 0) {
					currentNode = -1;
				}

				return sphere;
			}
			else {
				currentNode = (currentNode * 2) + 1;
			}

		}
		else {
			int node = currentNode + 2;

			while (!(node % 2)) {
				node = node / 2;
			}
			currentNode = node - 1;

			if (currentNode == 0) {
				currentNode = -1;
			}
		}
	}
	return nullptr;
}

void BVH::sortRecursive(std::vector<Sphere>& spheres, int start, int end, int recurCount) {
	if (end - start < 1)
		return;

	AABB bounds;

	for (int i = start; i < end; i++) {
		bounds.grow(spheres[i].getAABB());
	}

	int splitAxis = bounds.longestAxis();
	//int low = start;
	//int high = end - 1;

	/*while (low <= high) {
		if (spheres[low].position()[splitAxis] <= bounds.center()[splitAxis]) {
			low++;
		}
		else if (spheres[high].position()[splitAxis] > bounds.center()[splitAxis]) {
			high--;
		}
		else {
			std::swap(spheres[low], spheres[high]);
			low++;
			high--;
		}
	}*/
	int mid = start + (end - start) / 2;

	std::nth_element(
		spheres.begin() + start,
		spheres.begin() + mid,
		spheres.begin() + end,
		[splitAxis](const Sphere& a, const Sphere& b)
		{
			return a.position()[splitAxis] < b.position()[splitAxis];
		}
	);
	/*int mid = start+(end)/2;*/

	// Prevent empty partitions.
	if (mid == start || mid == end)
		mid = start + (end - start) / 2;

	if (recurCount >= nodes.size()) {
		nodes.resize(recurCount + 1); // Grows the vector and default-initializes any gap elements
	}
	nodes[recurCount].bounds = bounds;

	if (end - start > 1) {
		nodes[recurCount].primCount = 0;
		nodes[recurCount].firstPrimIndex = 0;
		sortRecursive(spheres, start, mid, (2 * recurCount) + 1);
		sortRecursive(spheres, mid, end, (2 * recurCount) + 2);
	}
	else if (end - start == 1) {
		nodes[recurCount].primCount = 1;
		nodes[recurCount].firstPrimIndex = start;
		return;
	}
	return;
}
