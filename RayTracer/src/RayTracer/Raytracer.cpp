#include "RayTracer.h"


RayTracer::RayTracer(const std::vector<Sphere>& spheres, BVH& bvh) : m_Spheres(spheres), m_BVH(bvh){}

color RayTracer::Trace(ray& r, const bool& useBVH) {
	color finalColor{ 1,1,1 };
	constexpr int rayBounce = 1;
	for (int i = 0; i < rayBounce + 1; i++) {
		float closestHit = std::numeric_limits<float>::max();
		//const Sphere* sphere = nullptr;

		int currentNode = 0;

		const Sphere* sphere = nullptr;

		if (useBVH) {
			bool sphereFound = false;
			int boundingBoxHits = 0;
			while (!sphereFound) {
				sphere = m_BVH.searchIntersect(r.orig, r.dir, m_Spheres, currentNode, boundingBoxHits);
				if (sphere) {
					double hitDistance = HitSphere(*sphere, r);
					if ((hitDistance > 0.0) && (closestHit > hitDistance)) {
						closestHit = hitDistance;
						sphereFound = true;
						break;
					}
					else {
						sphere = nullptr;
						continue;
					}
				}
				break;
			}
		}
		else {
			for (const Sphere& selectedSphere : m_Spheres) {
				double hitDistance = HitSphere(selectedSphere, r);
				if ((hitDistance > 0.0) && (closestHit > hitDistance)) {
					closestHit = hitDistance;
					sphere = &selectedSphere;
				}
			}
		}

		if (sphere) {
			vec3 N = unit_vector(r.at(closestHit) - sphere->position());
			//double shade = std::max(dot(N, r.dir), double(0));
			//double shade = dot(N, r.dir);
			r.orig = r.at(closestHit);
			r.dir = r.dir - (dot(r.dir, N) * N * 2);
			color Color = sphere->Color;
			//color Color = { 1,1,1 };
			double shade = std::max(dot(N, unit_vector(vec3(1, 1, 1))), double(0));
			if (sphere->Emission > 1) {
				finalColor = finalColor * sphere->Emission * Color;
				break;
			}
			finalColor = finalColor * Color;
			continue;
		}

		vec3 unit_direction = unit_vector(r.direction());
		auto a = 0.5 * (unit_direction.y() + 1.0);
		finalColor = finalColor * ((1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		//finalColor = 1 * (color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		/*finalColor *= 0.2;*/
		break;
	}
	return finalColor.clip(0, 1);
}

inline double RayTracer::HitSphere(const Sphere& sphere, const ray& r){
	vec3 oc = sphere.position() - r.origin();
	auto a = r.direction().lengthSquared();
	auto h = dot(r.direction(), oc);
	auto c = oc.lengthSquared() - sphere.radius * sphere.radius;
	auto discriminant = h * h - a * c;

	if (discriminant < 0) {
		return -1.0;
	}
	else {
		return (h - std::sqrt(discriminant)) / a;
	}
}