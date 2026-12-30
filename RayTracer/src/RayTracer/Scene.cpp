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
        sphere.centerRadius = glm::vec4(
            distrib(gen) * 10,
            distrib(gen) * 10,
            distrib(gen) * 10 - 5,
            udistrib(gen) / 2
        );

        sphere.colorEmission = glm::vec4(
            udistrib(gen),
            udistrib(gen),
            udistrib(gen),
            udistrib(gen)
        );

        sphere.material = glm::vec4(
            1.0f, // Roughness
            udistrib(gen), // Metallic
            0.0f,
            0.0f
        );

        sphere.material = glm::vec4(
            1.0f, // Roughness
            1.0f, // Roughness
            1.0f, // Roughness
            1.0f // Roughness
        );

        //sphere.material = glm::vec4(
        //    0.0f, // Roughness
        //    1.0f, // Metallic
        //    0.0f,
        //    0.0f
        //);
    }

    float mult = 5;

    if (count >= 2)
    {
        spheres[0].centerRadius = glm::vec4(-1, 0, -1.0f, 0.5f);
        spheres[0].colorEmission = glm::vec4(1, 1, 1, 5);

        spheres[1].centerRadius = glm::vec4(1, 0, -1.0f, 0.5f);
        spheres[1].colorEmission = glm::vec4(0.5f, 0, 1, 0);

        // First sphere: relatively smooth, metallic orange
        spheres[0].material = glm::vec4(0.2f, 1.0f, 0.0f, 0.0f);

        // Second sphere: rougher, non-metallic purple
        spheres[1].material = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
    }

    return spheres;
}