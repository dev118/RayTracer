#pragma once

#include "color.h"

struct AABB;

struct Sphere {
	float x, y, z;
	float radius;
	color Color;
	float Emission;

	vec3 position() const;

	AABB getAABB() const;
};