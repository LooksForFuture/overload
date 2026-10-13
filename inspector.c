#include <inspector.h>

#ifndef NO_EDITOR

#include <all_components.h>
#include <entity.h>
#include <component_interfaces.h>
#include <editor.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void inspect_entity(Entity entity)
{
	if (!is_entity_valid(entity)) return;

	int com_count = 0; /* component_count */
	const int *components = get_entity_components(entity, &com_count);
	const component_interface *interfaces =
		get_component_interfaces();

	editor_layout_row_dynamic(0, 1);
	if (editor_button("destroy")) destroy_entity(entity);
	for (int i = 0; i < com_count; i++) {
		int index = components[i];
		interfaces[index].inspector_default(entity);
	}
}

void inspector_inspect(Entity entity)
{
	if (editor_begin("Inspector", &(SDL_Rect){30, 30, 250, 250})) {
		inspect_entity(entity);
	} editor_end();
}

void Entity_inspector_widget(EntityIndex index, const Entity *e,
			     void (*setter)(EntityIndex, Entity))
{
	(void)index;
	(void)e;
	(void)setter;
}

void vec2_inspector_widget(EntityIndex index, const vec2 *v,
			   void (*setter)(EntityIndex, vec2))
{
	float new_x;
	float new_y;
	editor_layout_row_dynamic(0, 2);
	new_x = editor_propertyf("#x", FLT_MIN, v->x, FLT_MAX);
	new_y = editor_propertyf("#y", FLT_MIN, v->y, FLT_MAX);

	if (new_x != v->x || new_y != v->y) {
		vec2 new_vec = (vec2){new_x, new_y};
		setter(index, new_vec);
	}
}

void vec3_inspector_widget(EntityIndex index, const vec3 *v,
			   void (*setter)(EntityIndex, vec3))
{

	float new_x;
	float new_y;
	float new_z;
	editor_layout_row_dynamic(0, 3);
	new_x = editor_propertyf("#x", FLT_MIN, v->x, FLT_MAX);
	new_y = editor_propertyf("#y", FLT_MIN, v->y, FLT_MAX);
	new_z = editor_propertyf("#z", FLT_MIN, v->z, FLT_MAX);

	if (new_x != v->x || new_y != v->y || new_z != v->z) {
		vec3 new_vec = (vec3){new_x, new_y, new_x};
		setter(index, new_vec);
	}
}

void bool_inspector_widget(EntityIndex index, const bool *b,
			   void (*setter)(EntityIndex, bool))
{
	(void)index;
	(void)setter;
	editor_layout_row_dynamic(0, 1);
	editor_label(*b ? "true": "false", ED_ALIGN_CENTER);
}

void float_inspector_widget(EntityIndex index, const float *f,
			    void (*setter)(EntityIndex, float))
{
	float new_f;
	editor_layout_row_dynamic(0, 1);
	new_f = editor_propertyf("#", FLT_MIN, *f, FLT_MAX);
	if (new_f != *f) {
		setter(index, new_f);
	}
}

void int_inspector_widget(EntityIndex index, const int *i,
			  void (*setter)(EntityIndex, int))
{
	int new_i;
	editor_layout_row_dynamic(0, 1);
	new_i = editor_propertyi("#", INT_MIN, *i, INT_MAX);
	if (new_i != *i) {
		setter(index, new_i);
	}
}

void GameTexture_inspector_widget(EntityIndex index,
				  const GameTexture *gt,
				  void (*setter)(EntityIndex,
						 GameTexture))
{
	(void)index;
	(void)gt;
	(void)setter;
}

#else

void editor_dummy() {}

#endif /* NO_EDITOR */
