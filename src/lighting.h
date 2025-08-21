#ifndef LIGHTING
#define LIGHTING
#include <malloc.h>
#include <gccore.h>
#include <ogcsys.h>
#include <gccore.h>
#include "utils.h"
#include "entity.h"
void light_model(struct Entity *entity);
struct Light {
	Vector light_pos;
	Color color;
	GXLightObj light_obj;
};
void set_lighting(Color ambient_color);
struct Light *generate_light(Color color, Vector light_pos);
void set_active_light(struct Light *light);
void free_light(struct Light *light);
#endif
