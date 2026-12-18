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
			glm::vec3 N = glm::normalize(r.at(closestHit) - sphere->position());
			//double shade = std::max(dot(N, r.dir), double(0));
			//double shade = dot(N, r.dir);
			r.orig = r.at(closestHit);
			r.dir = r.dir - (dot(r.dir, N) * N * 2.0f);
			color Color = sphere->Color;
			//color Color = { 1,1,1 };
			double shade = std::max(dot(N, glm::normalize(glm::vec3(1, 1, 1))), 0.0f);
			if (sphere->Emission > 1) {
				finalColor = finalColor * sphere->Emission * Color;
				break;
			}
			finalColor = finalColor * Color;
			continue;
		}

		glm::vec3 unit_direction = glm::normalize(r.direction());
		float a = 0.5 * (unit_direction.y + 1.0);
		finalColor = finalColor * ((1.0f - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		//finalColor = 1 * (color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0));
		/*finalColor *= 0.2;*/
		break;
	}
	return glm::clamp(finalColor, 0.0f, 1.0f);
}

void RayTracer::Render(Frame& frame, const Camera& camera) {
	//auto aspect_ratio = 16.0 / 9.0;
	int& imageWidth = frame.width;

	// Calculate the image height, and ensure that it's at least 1.
	int& imageHeight = frame.height;/*int(image_width / aspect_ratio);*/
	imageHeight = (imageHeight < 1) ? 1 : imageHeight;

	float focalLength = 6.0f;
	float viewportHeight = 3.0;
	float viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);

	// Calculate the vectors across the horizontal and down the vertical viewport edges.

	glm::vec3 viewportU = viewportWidth * camera.GetRight();
	glm::vec3 viewportV = viewportHeight * camera.GetUp();


	// Calculate the horizontal and vertical delta vectors from pixel to pixel.
	glm::vec3 pixelDeltaU = viewportU / float(imageWidth);
	glm::vec3 pixelDeltaV = viewportV / float(imageHeight);

	// Calculate the location of the upper left pixel.
	glm::vec3 viewportLowerLeft = camera.GetPosition() +
		focalLength * camera.GetForward() - viewportU / 2.0f - viewportV / 2.0f;

	glm::vec3 pixel00Loc = viewportLowerLeft + 0.5f * (pixelDeltaU + pixelDeltaV);

	std::vector<int> rows(imageHeight);
	std::vector<int> columns(imageWidth);

	std::iota(rows.begin(), rows.end(), 0);	
	std::iota(columns.begin(), columns.end(), 0);

	std::for_each(std::execution::par, rows.begin(), rows.end(), [&](const int& y) {
		std::for_each(std::execution::par, columns.begin(), columns.end(), [&](const int& x) {
			glm::vec3 pixel_center = pixel00Loc + (float(x) * pixelDeltaU) + (float(y) * pixelDeltaV);
			auto ray_direction = pixel_center - camera.GetPosition();
			ray r(camera.GetPosition(), ray_direction);

			color pixel_color = Trace(r);

			frame.set_pixel(x, y, pixel_color[0] * 255, pixel_color[1] * 255, pixel_color[2] * 255);
		});
	});
}

double RayTracer::HitSphere(const Sphere& sphere, const ray& r) {
	glm::vec3 oc = sphere.position() - r.origin();
	float a = glm::dot(r.direction(), r.direction());
	float h = dot(r.direction(), oc);
	float c = glm::dot(oc, oc) - sphere.radius * sphere.radius;
	float discriminant = h * h - a * c;

	if (discriminant < 0) {
		return -1.0;
	}
	else {
		return (h - std::sqrt(discriminant)) / a;
	}
}