#include "RayTracer.h"

#include <execution>


RayTracer::RayTracer(const std::vector<Sphere>& spheres, BVH& bvh) : m_Spheres(spheres), m_BVH(bvh) {}

color RayTracer::Trace(ray& r) {
	color finalColor{ 1,1,1 };
	constexpr int rayBounce = 1;
	for (int i = 0; i < rayBounce + 1; i++) {
		float closestHit = std::numeric_limits<float>::max();
		//const Sphere* sphere = nullptr;

		int currentNode = 0;

		const Sphere* sphere = nullptr;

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

void RayTracer::Render(Frame& frame, const Camera& camera) {
	//auto aspect_ratio = 16.0 / 9.0;
	int& imageWidth = frame.width;

	// Calculate the image height, and ensure that it's at least 1.
	int& imageHeight = frame.height;/*int(image_width / aspect_ratio);*/
	imageHeight = (imageHeight < 1) ? 1 : imageHeight;

	auto focalLength = 6.0f;
	auto viewportHeight = 3.0;
	auto viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);

	// Calculate the vectors across the horizontal and down the vertical viewport edges.

	auto viewportU = viewportWidth * camera.GetRight();
	auto viewportV = viewportHeight * camera.GetUp();


	// Calculate the horizontal and vertical delta vectors from pixel to pixel.
	auto pixelDeltaU = viewportU / imageWidth;
	auto pixelDeltaV = viewportV / imageHeight;

	// Calculate the location of the upper left pixel.
	auto viewportLowerLeft = camera.GetPosition() +
		focalLength * camera.GetForward() - viewportU / 2 - viewportV / 2;

	auto pixel00Loc = viewportLowerLeft + 0.5 * (pixelDeltaU + pixelDeltaV);

	std::vector<int> rows(imageHeight);
	std::vector<int> columns(imageWidth);

	std::iota(rows.begin(), rows.end(), 0);	
	std::iota(columns.begin(), columns.end(), 0);

	std::for_each(std::execution::par, rows.begin(), rows.end(), [&](const int& y) {
		std::for_each(std::execution::par, columns.begin(), columns.end(), [&](const int& x) {
			auto pixel_center = pixel00Loc + (x * pixelDeltaU) + (y * pixelDeltaV);
			auto ray_direction = pixel_center - camera.GetPosition();
			ray r(camera.GetPosition(), ray_direction);

			color pixel_color = Trace(r);

			frame.set_pixel(x, y, pixel_color[0] * 255, pixel_color[1] * 255, pixel_color[2] * 255);
		});
	});
}

double RayTracer::HitSphere(const Sphere& sphere, const ray& r) {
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