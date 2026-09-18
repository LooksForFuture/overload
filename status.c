#include <status.h>
#include <entity.h>
#include <component.h>

#define STATUS_FIELDS(field) \
	STATUS_PUBLIC_FIELDS(field)

static decl_component_storage(status,
			      STATUS_PUBLIC_FIELDS,
			      STATUS_FIELDS)

static inline void status_init_private(void) {}
static inline void status_shutdown_private(void) {}

void status_start(void) {}

static inline void status_add_private(Entity ent, EntityIndex index)
{
	(void)ent;
	(void)index;
}

static inline void status_rem_private(Entity ent, EntityIndex index)
{
	(void)ent;
	(void)index;
}

static inline float
status_speed_impl(EntityIndex id)
{
	return status_data.speed[id];
}

static inline void
status_set_speed_impl(EntityIndex id, float speed)
{
	status_data.speed[id] = speed;
}
