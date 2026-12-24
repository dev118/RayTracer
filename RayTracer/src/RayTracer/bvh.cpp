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




BVH::BVH(std::vector<Sphere>& spheres) : nodes(2 * spheres.size() - 1) {
	sortRecursive(spheres, 0, spheres.size(), 0);
}

//const Sphere* BVH::searchIntersect(glm::vec3 rayOrigin, glm::vec3 Dir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const {
//	while (currentNode >= 0 && currentNode < nodes.size()) {
//		if (nodes[currentNode].rayIntersect(rayOrigin, Dir)) {
//			boundingBoxHits++;
//			if (nodes[currentNode].isLeaf()) {
//				const Sphere* sphere = &spheres[nodes[currentNode].firstPrimIndex];
//				int node = currentNode + 2;
//
//				while (!(node % 2)) {
//					node = node / 2;
//				}
//				currentNode = node - 1;
//
//				if (currentNode == 0) {
//					currentNode = -1;
//				}
//
//				return sphere;
//			}
//			else {
//				currentNode = (currentNode * 2) + 1;
//			}
//
//		}
//		else {
//			int node = currentNode + 2;
//
//			while (!(node % 2)) {
//				node = node / 2;
//			}
//			currentNode = node - 1;
//
//			if (currentNode == 0) {
//				currentNode = -1;
//			}
//		}
//	}
//	return nullptr;
//}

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
	
	nodes[recurCount].boundsMin = glm::vec4(bounds.min, 0.0f);
	nodes[recurCount].boundsMax = glm::vec4(bounds.max, 0.0f);

	if (end - start > 1) {
		nodes[recurCount].metadata = glm::ivec4(0, 0, 0, 0);
		sortRecursive(spheres, start, mid, (2 * recurCount) + 1);
		sortRecursive(spheres, mid, end, (2 * recurCount) + 2);
	}
	else if (end - start == 1) {
		nodes[recurCount].metadata = glm::ivec4(start, 1, 0, 0);
		return;
	}
	return;
}
