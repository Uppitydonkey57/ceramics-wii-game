#ifndef MODEL_LIST
#define MODEL_LIST
#include <ogcsys.h>
#include <gccore.h>
extern f32 *hand_model_vertices;
extern f32 *hand_model_texture_coords;

extern f32 *wheel_model_vertices;
extern f32 *wheel_model_texture_coords;

extern f32 *floor_model_vertices;
extern f32 *floor_model_texture_coords;

extern f32 *drop_shadow_model_vertices;
extern f32 *drop_shadow_model_texture_coords;

extern f32 *clay_model_vertices;
extern f32 *clay_model_texture_coords;

extern f32 *clay2_model_vertices;
extern f32 *clay2_model_texture_coords;

extern f32 *clay3_model_vertices;
extern f32 *clay3_model_texture_coords;
void init_models();
//s16 hand_model_vertices[3] = {1,2,3};
#endif
