#ifndef COLOR_h
#define COLOR_h

#include "glm/glm.hpp"

#include <iostream>

using color = glm::vec3;

void write_color(std::ostream& out, const color& pixel_color);

#endif