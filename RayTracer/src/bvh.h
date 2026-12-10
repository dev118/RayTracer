#include <vector>

#include "vec3.h"
#include "color.h"

struct AABB {
	vec3 min{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
	vec3 max{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };

	AABB() {}

	AABB(vec3 MIN, vec3 MAX){}

	void grow(const AABB& box) {}

	int longestAxis() const {}

	vec3 center() const {}
};


struct Sphere {
	float x, y, z;
	float radius;
	color Color;
	float Emission;

	vec3 position() const {}

	AABB getAABB() const {}
};

struct BVHNode {
	AABB bounds;
	int firstPrimIndex = 0; // If leaf, index into the sphere array
	int primCount = 0;       // If > 0, this is a leaf node

	inline bool isLeaf() const {}

	inline bool rayIntersect(vec3 rayOrigin, vec3 invDir) const {}
};

struct BVH {
	std::vector<BVHNode> nodes;

	BVH(std::vector<Sphere>& spheres) {}

	const Sphere* searchIntersect(vec3 rayOrigin, vec3 invDir, const std::vector<Sphere>& spheres, int& currentNode, int& boundingBoxHits) const {}

private:
	void sortRecursive(std::vector<Sphere>& spheres, int start, int end, int recurCount) {}

};

