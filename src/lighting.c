#include "lighting.h"

inline void apply_lighting(u8 *color_array, int i, u8 light_level) {
	color_array[i*12] = light_level;
	color_array[i*12+1] = light_level;
	color_array[i*12+2] = light_level;
	color_array[i*12+4] = light_level;
	color_array[i*12+5] = light_level;
	color_array[i*12+6] = light_level;
	color_array[i*12+8] = light_level;
	color_array[i*12+9] = light_level;
	color_array[i*12+10] = light_level;
}
guVector light_dir = {1,1,0};
void light_model(struct Entity *entity) {
	guVector left_vec;
	guVector forward_vec;
	guVector normal_vec;
	for (int i = 0; i < (entity->model->vertices->size)/9; i++) {
		Mtx point_matrix;
		get_transformed_mtx(point_matrix, entity);
		guVector point1 = {entity->model->vertices->data[i*9], entity->model->vertices->data[i*9+1], entity->model->vertices->data[i*9+2]};
		guVector point2 = {entity->model->vertices->data[i*9+3], entity->model->vertices->data[i*9+4], entity->model->vertices->data[i*9+5]};
		guVector point3 = {entity->model->vertices->data[i*9+6], entity->model->vertices->data[i*9+7], entity->model->vertices->data[i*9+8]};
		guVecMultiply(point_matrix, &point1, &point1);
		guVecMultiply(point_matrix, &point2, &point2);
		guVecMultiply(point_matrix, &point3, &point3);
		//guVecMultiply(point_matrix, &point1, &point1);
		//guVecMultiply(point_matrix, &point2, &point2);
		//guVecMultiply(point_matrix, &point3, &point3);
		guVecSub(&point2, &point1, &left_vec);
		guVecSub(&point3, &point1, &forward_vec);
		guVecCross(&left_vec, &forward_vec, &normal_vec);
		guVecNormalize(&light_dir);
		guVecNormalize(&normal_vec);
		f32 light_magnitude = 1+guVecDotProduct(&light_dir, &normal_vec);

		//#define CELLSHADING
#ifdef CELLSHADING
		apply_lighting(entity->model->colors, i, 255);
		if (light_magnitude < 1.9) {
			apply_lighting(entity->model->colors, i, 230);
		}
		if (light_magnitude < 1.8) {
			apply_lighting(entity->model->colors, i, 200);
		}
		if (light_magnitude < 1.5) {
			apply_lighting(entity->model->colors, i, 150);
		}
		if (light_magnitude < 1) {
			apply_lighting(entity->model->colors, i, 100);
		}
		if (light_magnitude < 0.6) {
			apply_lighting(entity->model->colors, i, 50);
		}
#else
		entity->model->colors[i*12] = light_magnitude*100 + 250;
		entity->model->colors[i*12+1] = light_magnitude*100 + 250;
		entity->model->colors[i*12+2] = light_magnitude*100 + 250;
		entity->model->colors[i*12+4] = light_magnitude*100 + 250;
		entity->model->colors[i*12+5] = light_magnitude*100 + 250;
		entity->model->colors[i*12+6] = light_magnitude*100 + 250;
		entity->model->colors[i*12+8] = light_magnitude*100 + 250;
		entity->model->colors[i*12+9] = light_magnitude*100 + 250;
		entity->model->colors[i*12+10] = light_magnitude*100 + 250;
#endif
	}
}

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
