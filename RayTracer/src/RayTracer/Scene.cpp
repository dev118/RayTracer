#include "Scene.h"

#include<random>

Scene::Scene(std::size_t sphereCount) : m_Spheres(CreateSpheres(sphereCount)), m_BVH(m_Spheres){}

const std::vector<Sphere>& Scene::GetSpheres() const {
	return m_Spheres;
}

BVH& Scene::GetBVH(){
	return m_BVH;
}

const BVH& Scene::GetBVH() const
{
    return m_BVH;
}

std::vector<Sphere> Scene::CreateSpheres(std::size_t count){
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> udistrib(0.0f, 1.0f);
    std::uniform_real_distribution<float> distrib(-1.0f, 1.0f);

    std::vector<Sphere> spheres(count);

    for (Sphere& sphere : spheres)
    {
        sphere.x = distrib(gen) * 10;
        sphere.y = distrib(gen) * 10;
        sphere.z = distrib(gen) * 10 - 5;

        sphere.radius = udistrib(gen) / 2;

        sphere.Color = {
            udistrib(gen),
            udistrib(gen),
            udistrib(gen)
        };

        sphere.Emission = udistrib(gen);
    }

    float mult = 2;

    if (count >= 2)
    {
        spheres[0].x = -1;
        spheres[0].y = 0;
        spheres[0].z = -1.0f;
        spheres[0].radius = 0.5f;
        spheres[0].Color = { 1, 0.5, 0 };
        spheres[0].Emission *= mult;

        spheres[1].x = 1;
        spheres[1].y = 0;
        spheres[1].z = -1.0f;
        spheres[1].radius = 0.5f;
        spheres[1].Color = { 0.5, 0, 1 };
        spheres[1].Emission *= mult;
    }

    return spheres;
}