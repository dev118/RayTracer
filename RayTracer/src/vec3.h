#pragma once

#include <cmath>
#include <iostream>

class vec3 {
public:
	double e[3];

	vec3() : e(0, 0, 0) {}
	vec3(const double& x, double y, double z) : e(x, y, z) {}

	double x() const { return e[0]; }
	double y() const { return e[1]; }
	double z() const { return e[2]; }

	vec3 operator-() const { return vec3{ -e[0], -e[1], -e[2] }; }
	double operator[](int i) const { return e[i]; }
	double& operator[](int i) { return e[i]; }

	vec3& operator+=(vec3 v) {
		e[0] += v[0];
		e[1] += v[1];
		e[2] += v[2];
		return *this;
	}

	vec3& operator-=(vec3 v) {
		e[0] -= v[0];
		e[1] -= v[1];
		e[2] -= v[2];
		return *this;
	}

	vec3& operator*=(float t) {
		e[0] *= t;
		e[1] *= t;
		e[2] *= t;
		return *this;
	}

	vec3& operator/=(float t) {
		return *this *= 1 / t;
	}

	double length() const {
		return std::sqrt(lengthSquared());

	}

	double lengthSquared() const {
		return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
	}

	vec3& clip(double min, double max) {
		e[0] = std::min(std::max(min, e[0]), max);
		e[1] = std::min(std::max(min, e[1]), max);
		e[2] = std::min(std::max(min, e[2]), max);
		return *this;
	}
};

using point3 = vec3;

inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
	return out << v[0] << ' ' << v[1] << ' ' << v[2];
}

inline vec3 operator+(const vec3& u, const vec3& v) {
	return vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline vec3 operator-(const vec3& u, const vec3& v) {
	return vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline vec3 operator*(const vec3& u, const vec3& v) {
	return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline vec3 operator*(double t, const vec3& v) {
	return vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline vec3 operator*(const vec3& v, double t) {
	return t * v;
}

inline vec3 operator/(const vec3& v, double t) {
	return (1 / t) * v;
}

inline vec3 operator/(double t, const vec3& v) {
	return (1 / t) * v;
}

inline vec3 min(const vec3& u, const vec3& v) {
	return vec3{ 
		std::min(u.x(), v.x()), 
		std::min(u.y(), v.y()), 
		std::min(u.z(), v.z()) 
	};
}

inline vec3 max(const vec3& u, const vec3& v) {
	return vec3{ 
		std::max(u.x(), v.x()), 
		std::max(u.y(), v.y()), 
		std::max(u.z(), v.z()) 
	};
}

inline double dot(const vec3& u, const vec3& v) {
	return u.e[0] * v.e[0]
		+ u.e[1] * v.e[1]
		+ u.e[2] * v.e[2];
}

inline vec3 cross(const vec3& u, const vec3& v) {
	return vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
		u.e[2] * v.e[0] - u.e[0] * v.e[2],
		u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline vec3 unit_vector(const vec3& v) {
	return v / v.length();
}