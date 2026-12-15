
#pragma once

#include <vector>

#include "../ray.h"
#include "../sphere.h"
#include "../bvh.h"
#include "../color.h"

class RayTracer
{
public:
    RayTracer(const std::vector<Sphere>& spheres, BVH& bvh);

    color Trace(ray& r, const bool& useBVH);

private:
    const std::vector<Sphere>& m_Spheres;
    BVH& m_BVH;

    inline double HitSphere(const Sphere& sphere, const ray& r);
};
