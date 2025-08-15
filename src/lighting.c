#include "lighting.h"

void set_lighting(Color ambient_color) {
	GXColor color = {ambient_color.r,ambient_color.g,ambient_color.b,ambient_color.a};
	GX_SetChanAmbColor(GX_COLOR0, color);

	GX_SetChanCtrl(
			GX_COLOR0, GX_ENABLE,
			GX_SRC_REG, GX_SRC_REG,
			GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);

}

struct Light *generate_light(Color color, Vector light_pos) {
	struct Light *light = malloc(sizeof(struct Light));
	light->color = color;
	light->light_pos = light_pos;
	GX_InitLightPos(&light->light_obj, light->light_pos.x, light->light_pos.y, light->light_pos.z);
	GXColor gxcolor = {color.r,color.g,color.b,color.a};
	GX_InitLightColor(&light->light_obj, gxcolor);
	return light;
}

void set_active_light(struct Light *light) {
	GX_LoadLightObj(&light->light_obj, GX_LIGHT0);
}

void free_light(struct Light *light) {
	free(light);
}
