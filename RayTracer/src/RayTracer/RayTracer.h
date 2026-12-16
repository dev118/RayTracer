#pragma once

#include <vector>

#include "../ray.h"
#include "../sphere.h"
#include "../bvh.h"
#include "../color.h"

#include "../Renderer/Camera.h"
#include "../Renderer/Frame.h"

class RayTracer
{
public:
    RayTracer(const std::vector<Sphere>& spheres, BVH& bvh);
    color Trace(ray& r);

    void Render(Frame& frame, const Camera& camera);

private:
    const std::vector<Sphere>& m_Spheres;
    BVH& m_BVH;

    double HitSphere(const Sphere& sphere, const ray& r);
};
