#pragma once

#include <vector>
#include <cstddef>

#include "../sphere.h"
#include "../bvh.h"

class Scene {
public:
	Scene(std::size_t sphereCount);

	const std::vector<Sphere>& GetSpheres() const;
	BVH& GetBVH();

private:
	std::vector<Sphere> m_Spheres;
	BVH m_BVH;

	std::vector<Sphere> CreateSpheres(std::size_t count);
};