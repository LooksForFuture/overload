#ifndef SRENDER_H
#define SRENDER_H

#include <component.h>
#include <gmath.h>
#include <r_main.h>

#define SRENDER_PUBLIC_FIELDS(field) \
	field(srender, GameTexture, sprite) \
	field(srender, vec3, color)

decl_component(srender, SRENDER_PUBLIC_FIELDS);

void srender_draw_all(vec2);

#endif /* SRENDER_H */
