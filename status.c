#include <status.h>
#include <entity.h>
#include <component.h>

#include <gmath.h>
#include <transform.h>
#include <r_main.h>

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
	status_data.max_health[index] = 100;
	status_data.health[index] = 100;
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

static inline int
status_max_health_impl(EntityIndex id)
{
	return status_data.health[id];
}

static inline void
status_set_max_health_impl(EntityIndex id, int max_health)
{
	status_data.max_health[id] = max_health;
}

static inline int
status_health_impl(EntityIndex id)
{
	return status_data.health[id];
}

static inline void
status_set_health_impl(EntityIndex id, int health)
{
	Entity self;
	status_data.health[id] = health;
	if (health <= 0) {
		self = status_data.rev_map[id];
		destroy_entity(self);
	}
}

void status_draw(vec2 camera)
{
	for (int i = 1; i <= status_data.count; i++) {
		transform t;
		vec2 p, s;
		float h, max_h;

		t = transform_get(status_data.rev_map[i]);
		if (t.id == 0) continue;

		p = transform_position(t);
		s = transform_scale(t);

		h = (float)status_data.health[i];
		max_h = (float)status_data.max_health[i];
		if (max_h == 0) max_h = h;

		r_set_draw_color(0, 255, 0, 255);
		r_fill_rect(&(SDL_FRect) {
				p.x + GAME_VIEW_WIDTH / 2 -
				s.x / 2 - camera.x + (s.x * 0.25f)/2,
				-p.y + GAME_VIEW_HEIGHT / 2 +
				camera.y + 0.75f,
				(s.x * 0.75f) * h/max_h, s.y * 0.15f
			});
	}
}
