#pragma once

#include <vector>
#include <cstddef>

#include "sphere.h"
#include "bvh.h"

class Scene {
public:
	Scene(std::size_t sphereCount);

	const std::vector<Sphere>& GetSpheres() const;
	BVH& GetBVH();
	const BVH& GetBVH() const;

private:
	std::vector<Sphere> m_Spheres;
	BVH m_BVH;

	std::vector<Sphere> CreateSpheres(std::size_t count);
};

/*const std::vector<Sphere>& spheres = scene.GetSpheres();

	std::cout << "Printing before sorting spheres :\n";
	for (int i = 0; i < spheres.size(); i++) {
		std::cout << "{" << spheres[i].position() << "}, ";
	}
	std::cout << "\n\n";

	BVH& bvh = scene.GetBVH();

	std::cout << "Printing after sorting spheres :\n";
	for (int i = 0; i < spheres.size(); i++) {
		std::cout << "{" << spheres[i].position() << "}, ";
	}
	std::cout << "\n\n";

	std::cout << "Printing nodes(" << bvh.nodes.size() << ") :\n";
	for (int i = 0; i < bvh.nodes.size(); i++) {
		std::cout << "{(" << bvh.nodes[i].bounds.min << "), (" << bvh.nodes[i].bounds.max << ")}, ";
	}
	std::cout << "\n\n";*/