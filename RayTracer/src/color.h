#ifndef COLOR_h
#define COLOR_h

#include "vec3.h"

#include <iostream>

using color = vec3;

void write_color(std::ostream& out, const color& pixel_color);

#endif