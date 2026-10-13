#ifndef STATUS_H
#define STATUS_H

#include <component.h>
#include <gmath.h>
#include <stdbool.h>

#define STATUS_PUBLIC_FIELDS(field) \
	field(status, float, speed) \
	field(status, int, max_health) \
	field(status, int, health)

decl_component(status, STATUS_PUBLIC_FIELDS);

void status_draw(vec2 camera);

#endif /* STATUS_H */
