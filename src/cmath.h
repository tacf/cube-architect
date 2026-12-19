#ifndef CUBE_ARCHITECT_MATH_H
#define CUBE_ARCHITECT_MATH_H

#include "raylib.h"

bool point_in_rect(Vector2 point, Rectangle rect);

/* helper functions cause i don't like casting notation */
static inline Vector3 vec3(float x, float y, float z) { return (Vector3){x, y, z}; }

#endif
