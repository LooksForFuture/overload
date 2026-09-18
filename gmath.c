#include <gmath.h>

#include <math.h>

float vec2_length(vec2 v)
{
	float l = v.x * v.x + v.y * v.y;
	if (l > 0) return sqrtf(l);
	return 0;
}

vec2 vec2_normal(vec2 v)
{
	float l = vec2_length(v);
	if (l > 0) return (vec2){v.x / l, v.y / l};
	return v;
}
