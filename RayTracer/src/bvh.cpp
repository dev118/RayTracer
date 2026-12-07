#include "vec3.h"
//#include <algorithm>
//#include <cmath>

struct AABB {
	vec3 min{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
	vec3 max{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };

	AABB() {}

	AABB(vec3 MIN, vec3 MAX) : min(MIN), max(MAX) {}

	void grow(const AABB& box) {
		min[0] = std::min(min[0], box.min[0]);
		min[1] = std::min(min[1], box.min[1]);
		min[2] = std::min(min[2], box.min[2]);
		max[0] = std::max(max[0], box.max[0]);
		max[1] = std::max(max[1], box.max[1]);
		max[2] = std::max(max[2], box.max[2]);
	}

	int longestAxis() const {
		float dx = max[0] - min[0];
		float dy = max[1] - min[1];
		float dz = max[2] - min[2];
		if (dx > dy && dx > dz) return 0;
		return (dy > dz) ? 1 : 2;
	}

	vec3 center() const {
		return (min + max)/2;
	}
};


struct Sphere {
	float x, y, z;
	float radius;
	color Color;
	float Emission;

	vec3 position() const { return vec3(x, y, z); }

	AABB getAABB() const {
		vec3 min = { x - radius, y - radius, z - radius };
		vec3 max = { x + radius, y + radius, z + radius };
		return { min, max };
	}
};

struct BVHNode {
	AABB bounds;
	//int leftChild = -1;  // Index in the node array (for a flat tree array layout)
	//int rightChild = -1;
	int firstPrimIndex = 0; // If leaf, index into the sphere array
	int primCount = 0;       // If > 0, this is a leaf node

	inline bool isLeaf() const { return primCount > 0; }

	inline bool rayIntersect(vec3 rayOrigin, vec3 invDir) const{
		vec3 t0 = (bounds.min - rayOrigin) * invDir;
		vec3 t1 = (bounds.max - rayOrigin) * invDir;

		vec3 tmin = min(t0, t1);
		vec3 tmax = max(t0, t1);

		float tEnter = std::max(std::max(tmin.x(), tmin.y()), tmin.z());
		float tExit = std::max(std::max(tmax.x(), tmax.y()), tmax.z());

		return tExit >= std::max(tEnter, 0.0f);
	}
};

struct BVH {
	std::vector<BVHNode> nodes;

	BVH(std::vector<Sphere>& spheres) /*: nodes(2*spheres.size() - 1)*/ {
		/*sortRecursiveOld(spheres, 0, spheres.size(), 0);

		std::cout << "Printing nodes OLD(" << nodes.size() << ") :\n";
		for (int i = 0; i < nodes.size(); i++) {
			std::cout << "{(" << nodes[i].bounds.min << "), (" << nodes[i].bounds.max << ")}, ";
		}
		std::cout << "\n\n";

		nodes = {};*/
		sortRecursive(spheres, 0, spheres.size(), 0);
		buildNodes(spheres);

	}

	const Sphere * searchIntersect(vec3 rayOrigin, vec3 invDir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const {
		while (currentNode >= 0 && currentNode < nodes.size()) {
			if (nodes[currentNode].rayIntersect(rayOrigin, invDir)) {
				boundingBoxHits++;
				if (nodes[currentNode].isLeaf()) {
					const Sphere * sphere = &spheres[nodes[currentNode].firstPrimIndex];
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
				
				while (! (node % 2)) {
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
private:
	void buildNodes(std::vector<Sphere>& spheres) {
		
	};

	void sortRecursive(std::vector<Sphere>& spheres, int start, int end, int recurCount) {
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

};

