#ifndef GMATH_H
#define GMATH_H

/* game math */

typedef struct {
	float x, y;
} vec2;

typedef struct {
	float x, y, z;
} vec3;

float vec2_length(vec2);

vec2 vec2_normal(vec2);

#endif /* GMATH_H */
