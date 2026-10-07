#include <transform.h>
#include <entity.h>
#include <component.h>

#define TRANSFORM_FIELDS(field) \
	TRANSFORM_PUBLIC_FIELDS(field)

static decl_component_storage(transform,
			      TRANSFORM_PUBLIC_FIELDS,
			      TRANSFORM_FIELDS)

static inline void transform_init_private(void)
{
	Entity root_entity = get_root_entity();
	transform_add(root_entity);
}
static inline void transform_shutdown_private(void) {}

void transform_start(void) {}

static inline void transform_add_private(Entity ent, EntityIndex index)
{
	(void)ent;
	transform_data.position[index] = (vec2){0.0f, 0.0f};
	transform_data.rotation[index] = 0.0f;
	transform_data.scale[index] = (vec2){1.0f, 1.0f};
	/*
	transform_data.parent[index] = 0;
	transform_data.first_child[index] = 0;
	transform_data.prev_sibling[index] = 0;
	transform_data.next_sibling[index] = 0;
	*/
}

static inline void transform_rem_private(Entity ent, EntityIndex index)
{
	(void)ent;
	(void)index;
}

static inline vec2 transform_position_impl(EntityIndex id)
{
	return transform_data.position[id];
}

static inline void
transform_set_position_impl(EntityIndex id, vec2 new_pos)
{
	transform_data.position[id] = new_pos;
}

static inline float transform_rotation_impl(EntityIndex id)
{
	return transform_data.rotation[id];
}

static inline void
transform_set_rotation_impl(EntityIndex id, float new_rot)
{
	transform_data.rotation[id] = new_rot;
}

static inline vec2 transform_scale_impl(EntityIndex id)
{
	return transform_data.scale[id];
}

static inline void
transform_set_scale_impl(EntityIndex id, vec2 new_scale)
{
	transform_data.scale[id] = new_scale;
}

/*
static inline Entity
transform_parent_impl(EntityIndex id)
{
	return transform_data.parent[id];
}

static inline void
transform_set_parent_impl(EntityIndex self_id, Entity new_par)
{
	Entity self, cur_par, prev_sib, next_sib;
	EntityIndex new_par_id = 0, cur_par_id = 0,
		prev_sib_id = 0, next_sib_id = 0;

	if (!is_entity_valid(new_par)) return;

	self = transform_data.rev_map[self_id];
	cur_par = transform_data.parent[self_id];
	prev_sib = transform_data.prev_sibling[self_id];
	next_sib = transform_data.next_sibling[self_id];

	if (is_entity_valid(cur_par))
		cur_par_id = transform_get(cur_par).id;
	if (is_entity_valid(prev_sib))
		prev_sib_id = transform_get(prev_sib).id;
	if (is_entity_valid(next_sib))
		next_sib_id = transform_get(next_sib).id;

	new_par_id = transform_get(new_par).id;

	if (prev_sib_id != 0)
		transform_data.next_sibling[prev_sib_id] = next_sib_id;
	if (next_sib_id != 0)
		transform_data.prev_sibling[next_sib_id] = prev_sib_id;

	if (cur_par_id != 0) {
		if (transform_data.first_child[cur_par_id] == self_id) {
			transform_data.first_child[cur_par_id] = next_sib_id;
		}
	}

	if (transform_data.first_child[new_par_id] != 0) {
		Entity new_sib = transform_data.first_child[new_par_id];
		EntityIndex new_sib_id = transform_get(new_sib).id;
		transform_data.next_sibling[self_id] = new_sib;
		transform_data.prev_sibling[new_sib_id] = self;
	}
	transform_data.first_child[new_par_id] = self;
}
*/
