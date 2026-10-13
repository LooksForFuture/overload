#ifndef INSPECTOR_H
#define INSPECTOR_H

#include <stdbool.h>
#include <gmath.h>
#include <entity.h>
#include <r_main.h>

#ifndef NO_EDITOR
void inspector_inspect(Entity);

void Entity_inspector_widget(EntityIndex index, const Entity *e,
			     void (*setter)(EntityIndex, Entity));

void vec2_inspector_widget(EntityIndex, const vec2 *,
			   void (*setter)(EntityIndex, vec2));
void vec3_inspector_widget(EntityIndex, const vec3 *,
			   void (*setter)(EntityIndex, vec3));
void bool_inspector_widget(EntityIndex, const bool *,
			   void (*setter)(EntityIndex, bool));
void float_inspector_widget(EntityIndex, const float *,
			    void (*setter)(EntityIndex, float));
void int_inspector_widget(EntityIndex, const int *,
			    void (*setter)(EntityIndex, int));

void GameTexture_inspector_widget(EntityIndex, const GameTexture *,
				  void (*setter)(EntityIndex,
						 GameTexture));
#endif

#endif /* INSPECTOR_H */
