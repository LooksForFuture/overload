#ifndef STATUS_H
#define STATUS_H

#include <component.h>
#include <stdbool.h>

#define STATUS_PUBLIC_FIELDS(field) \
	field(status, float, speed)

decl_component(status, STATUS_PUBLIC_FIELDS);

#endif /* STATUS_H */
