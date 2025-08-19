#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <ogcsys.h>
#include <gccore.h>
#include <wiiuse/wpad.h>
#include <math.h>
#include "model.h"
#include "model_list.h"
#include "input.h"
#include "entity.h"
#include "sprite.h"
#include "textures.h"
#include "utils.h"
#include "lighting.h"

static void *xfb;
float hi;
static GXRModeObj *rmode;
GXColor	backgroundColor	= {143, 87, 101,	255};
static vu8	readyForCopy;

f32 test_vertices[108] = {-100,100,100,-100,-100,-100,-100,-100,100,-100,100,-100,100,-100,-100,-100,-100,-100,100,100,-100,100,-100,100,100,-100,-100,100,100,100,-100,-100,100,100,-100,100,100,-100,-100,-100,-100,100,-100,-100,-100,-100,100,-100,100,100,100,100,100,-100,-100,100,100,-100,100,-100,-100,-100,-100,-100,100,-100,100,100,-100,100,-100,-100,100,100,-100,100,100,100,100,-100,100,100,100,100,-100,100,100,-100,-100,100,100,-100,-100,100,-100,100,-100,-100,100,-100,100,-100,-100,100,100,100,100,100};
u8 test_vertex_indices[36] = {5,3,1,3,8,4,7,6,8,2,8,6,1,4,2,5,2,6,5,7,3,3,7,8,7,5,6,2,4,8,1,3,4,5,1,2};
f32 test_texture_coords[72] = {0.985514F,0.336195F,0.012486F,0.657884F,0.012486F,0.336195F,0.943803F,0.996011F,0.056197F,0.665401F,0.943803F,0.665401F,0.998920F,0.998665F,0.001080F,0.665466F,0.998920F,0.665466F,0.988390F,0.001005F,0.003766F,0.327022F,0.003766F,0.001005F,0.990695F,0.995938F,0.009306F,0.667474F,0.990695F,0.667474F,1.004683F,0.999461F,-0.004683F,0.665950F,1.004683F,0.665950F,0.985514F,0.336195F,0.985514F,0.657884F,0.012486F,0.657884F,0.943803F,0.996011F,0.056197F,0.996011F,0.056197F,0.665401F,0.998920F,0.998665F,0.001080F,0.998664F,0.001080F,0.665466F,0.988390F,0.001005F,0.988390F,0.327022F,0.003766F,0.327022F,0.990695F,0.995938F,0.009306F,0.995938F,0.009306F,0.667474F,1.004683F,0.999461F,-0.004683F,0.999461F,-0.004683F,0.665950F};

f32 test_vertices1[360] = {9,367,52,-182,100,283,9,100,389,5,-100,205,-182,100,283,-100,-100,100,-100,-100,-25,-100,100,-100,-100,-100,-100,5,-100,-25,78,-48,74,5,-100,205,182,100,52,78,-48,74,100,-100,-25,66,57,-44,100,-100,-100,-55,-57,-155,100,100,-100,100,-100,-25,100,-100,-100,100,-100,-100,5,-100,-25,-55,-57,-155,-100,-100,100,-182,100,52,-100,-100,-25,-100,100,-100,9,367,52,66,57,-44,100,100,-100,9,367,52,182,100,52,-100,-100,-100,5,-100,-25,-100,-100,-25,-100,100,-100,-55,-57,-155,-100,-100,-100,5,-100,-25,-100,-100,100,-100,-100,-25,204,48,309,63,-18,457,258,-70,376,182,100,52,9,100,389,204,48,309,258,-70,376,58,-218,273,131,-167,142,5,-100,205,131,-167,142,58,-218,273,5,-100,205,63,-18,457,9,100,389,204,48,309,131,-167,142,78,-48,74,9,367,52,-182,100,52,-182,100,283,5,-100,205,9,100,389,-182,100,283,-100,-100,-25,-182,100,52,-100,100,-100,5,-100,-25,100,-100,-25,78,-48,74,182,100,52,204,48,309,78,-48,74,66,57,-44,100,100,-100,100,-100,-100,100,100,-100,182,100,52,100,-100,-25,100,-100,-100,100,-100,-25,5,-100,-25,-100,-100,100,-182,100,283,-182,100,52,-100,100,-100,-182,100,52,9,367,52,100,100,-100,66,57,-44,9,367,52,-100,-100,-100,-55,-57,-155,5,-100,-25,-100,100,-100,66,57,-44,-55,-57,-155,5,-100,-25,5,-100,205,-100,-100,100,204,48,309,9,100,389,63,-18,457,182,100,52,9,367,52,9,100,389,258,-70,376,63,-18,457,58,-218,273,5,-100,205,78,-48,74,131,-167,142,5,-100,205,58,-218,273,63,-18,457,204,48,309,258,-70,376,131,-167,142}; 

#define	FIFO_SIZE (256*1024)

u32 test_texture_array[256] = {63487000,63487,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static void	copy_buffers(u32 unused);

u8 colors[]	ATTRIBUTE_ALIGN(32)	= {
255, 0,	0, 255,		// red
0, 255,	0, 255,		// green
0, 0, 255, 255};	// blue

void Initialise(void *fifoBuffer) {


	init_input();
	init_sprites();
	init_models();
	VIDEO_Init();

	rmode = VIDEO_GetPreferredMode(NULL);

	xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
	//console_init(xfb,20,20,rmode->fbWidth,rmode->xfbHeight,rmode->fbWidth*VI_DISPLAY_PIX_SZ);

	VIDEO_Configure(rmode);
	VIDEO_SetNextFramebuffer(xfb);
	VIDEO_SetPostRetraceCallback(copy_buffers);
	VIDEO_SetBlack(false);
	VIDEO_Flush();
	fifoBuffer = MEM_K0_TO_K1(memalign(32,FIFO_SIZE));
	memset(fifoBuffer,	0, FIFO_SIZE);

	GX_Init(fifoBuffer, FIFO_SIZE);
	GX_SetCopyClear(backgroundColor, 0x00ffffff);
	GX_SetViewport(0,0,rmode->fbWidth,rmode->efbHeight,0,1);
	GX_SetDispCopyYScale((f32)rmode->xfbHeight/(f32)rmode->efbHeight);
	GX_SetScissor(0,0,rmode->fbWidth,rmode->efbHeight);
	GX_SetDispCopySrc(0,0,rmode->fbWidth,rmode->efbHeight);
	GX_SetDispCopyDst(rmode->fbWidth,rmode->xfbHeight);
	GX_SetCopyFilter(rmode->aa,rmode->sample_pattern,GX_TRUE,rmode->vfilter);
	GX_SetFieldMode(rmode->field_rendering,((rmode->viHeight==2*rmode->xfbHeight)?GX_ENABLE:GX_DISABLE));

	GX_SetCullMode(GX_CULL_NONE);
	GX_CopyDisp(xfb,GX_TRUE);
	GX_SetDispCopyGamma(GX_GM_1_0);
}
#define WHEEL_SPEED_MAX 100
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
int main() {

	f32 wheel1_speed = 0;
	const f32 max_time = 1000;
	f32 time = max_time;
	Mtx	view;
	Mtx	modelmtx;//, modelView;
	Mtx44	projection;
	Mtx44	orthographic;
	void *fifoBuffer = NULL;
	Initialise(fifoBuffer);
	u8 entity_count = 0;
	struct Entity **entities = generate_entity_data();

	guVector camera =	{0.0F, 0.0F, 0.0F};
	guVector up =	{0.0F, 1.0F, 0.0F};
	guVector look	= {0.0F, -0.2F, -1.0F};
	//guVector look	= {0.0F, -0.0F, -1.0F};
	//guVector light_dir = {1,1,1};
	guVector light_dir = {1,1,0};

	guPerspective(projection, 60, (CONF_GetAspectRatio() == CONF_ASPECT_16_9) ? 16.0F/9.0F : 4.0F/3.0F, 10.0F,	4000.0F);
	guOrtho(orthographic,0,479,0,639,0,300);
	GX_LoadProjectionMtx(projection, GX_PERSPECTIVE);

	//struct Texture *test_tex = generate_texture(testface);
	//struct Texture *gameword_tex = generate_texture(gameword);
	//struct Texture *minecraft_tex = generate_texture(grassblock);
	struct Texture *palette_tex = generate_texture(palette);
	struct Texture *pixel_tex = generate_texture(pixel);
	//struct Entity *cube = add_entity(entities, &entity_count, generate_entity(generate_model(test_vertices, 108, test_texture_coords, 72), PASS_BY_REFERENCE, minecraft_tex, PASS_BY_REFERENCE, new_vector(0,0,-400),new_vector(1,1,1),new_vector(45,45,45))); 
	struct Entity *weird_mesh = generate_entity(generate_model(test_vertices1, 360, test_texture_coords, 72), PASS_BY_REFERENCE, pixel_tex, PASS_BY_REFERENCE, new_vector(-200,-100,-600), new_vector(1,1,1),new_vector(0,0,0));
	struct Model *hand_model = generate_model(hand_model_vertices, 6336, hand_model_texture_coords, 4224);
	struct Model *wheel_model = generate_model(wheel_model_vertices, 16128, wheel_model_texture_coords, 10752);
	struct Model *floor_model = generate_model(floor_model_vertices, 108, floor_model_texture_coords, 72);
	struct Model *clay_model = generate_model(clay3_model_vertices, 64512, clay3_model_texture_coords, 43008);
	struct Model *clay_model_simple = generate_model(clay2_model_vertices, 16128, clay2_model_texture_coords, 10752);
	struct Model *drop_shadow_model = generate_model(drop_shadow_model_vertices, 4032, drop_shadow_model_texture_coords, 2688);
	struct Entity *floor = generate_entity(floor_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(0,-2000,600),new_vector(300,10,300),new_vector(0,0,0));
	struct Entity *hand1 = generate_entity(hand_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(0,0,-650),new_vector(0.3,0.3,0.3),new_vector(0,0,0));
	struct Entity *hand2 = generate_entity(hand_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(0,0,-650),new_vector(0.3,0.3,0.3),new_vector(0,0,0));
	struct Entity *wheel1 = generate_entity(wheel_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(-300,-400,-800),new_vector(4,4,4),new_vector(0,0,0));
	struct Entity *wheel2 = generate_entity(wheel_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(300,-400,-800),new_vector(4,4,4),new_vector(0,0,0));
	struct Entity *drop_shadow1 = generate_entity(drop_shadow_model, PASS_BY_REFERENCE, palette_tex, PASS_BY_REFERENCE, new_vector(-330,-330,-800),new_vector(0.9,0.9,0.9),new_vector(0,0,0));
	struct Entity *clay1 = generate_entity(clay_model, PASS_BY_COPY, palette_tex, PASS_BY_REFERENCE, new_vector(-300,-250,-650),new_vector(1,1,1),new_vector(0,0,0));
	struct Entity *clay2 = generate_entity(clay_model, PASS_BY_COPY, palette_tex, PASS_BY_REFERENCE, new_vector(300,-250,-650),new_vector(1,1,1),new_vector(0,0,0));
	add_entity(entities, &entity_count, weird_mesh);
	struct Sprite *time_bar = generate_sprite(pixel_tex, PASS_BY_REFERENCE, new_vector2(319,20), new_vector2(10,10), 0);
	//struct Sprite *square2 = generate_sprite(test_tex, PASS_BY_REFERENCE, new_vector2(500,400), new_vector2(170,100), 0);
	u8 light_wait_frames = 1;
	u8 light_wait = 0;

	//guMtxIdentity(modelmtx);
	guLookAt(view, &camera,	&up, &look); 
	//Vector previous_hand1_pos = {0,0,0};
	guVector left_vec;
	guVector forward_vec;
	guVector normal_vec;
	f32 end_timer = 0;
	while (1) {
		if (controller1.home) {
			exit(0);
		}

		light_wait++;
		if (light_wait == light_wait_frames) {
			light_wait = 0;
			for (int i = 0; i < (clay1->model->vertices->size)/9; i++) {
				Mtx point_matrix;
				get_transformed_mtx(point_matrix, clay1);
				guVector point1 = {clay1->model->vertices->data[i*9], clay1->model->vertices->data[i*9+1], clay1->model->vertices->data[i*9+2]};
				guVector point2 = {clay1->model->vertices->data[i*9+3], clay1->model->vertices->data[i*9+4], clay1->model->vertices->data[i*9+5]};
				guVector point3 = {clay1->model->vertices->data[i*9+6], clay1->model->vertices->data[i*9+7], clay1->model->vertices->data[i*9+8]};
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

				#define CELLSHADING
#ifdef CELLSHADING
				apply_lighting(clay1->model->colors, i, 255);
				if (light_magnitude < 1.9) {
					apply_lighting(clay1->model->colors, i, 230);
				}
				if (light_magnitude < 1.8) {
					apply_lighting(clay1->model->colors, i, 200);
				}
				if (light_magnitude < 1.5) {
					apply_lighting(clay1->model->colors, i, 150);
				}
				if (light_magnitude < 1) {
					apply_lighting(clay1->model->colors, i, 100);
				}
				if (light_magnitude < 0.6) {
					apply_lighting(clay1->model->colors, i, 50);
				}
#else
				clay1->model->colors[i*12] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+1] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+2] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+4] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+5] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+6] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+8] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+9] = light_magnitude*100 + 250;
				clay1->model->colors[i*12+10] = light_magnitude*100 + 250;
#endif
			}
		}

		if (time > 0) {
			time--;
			update_input();
			hand1->position.x = ((controller1.ir_screen_x*2)-800);

			if (hand1->position.x > -30) {
				hand1->position.x = -30;
			}
			hand1->position.y = (-controller1.ir_screen_y)+200;
			if (hand1->position.y < -300) {
				hand1->position.y = -300;
			}
			//hand1->rotation.y = -40;

			hand2->position.x = ((controller2.ir_screen_x)-400)*1.3;
			if (hand2->position.x < 0) {
				hand2->position.x = 0;
			}
			if (controller1.up) {
				wheel1_speed++;
				if (wheel1_speed+1 > WHEEL_SPEED_MAX) {
					wheel1_speed = WHEEL_SPEED_MAX;
				}
			}
			if (controller1.down) {
				wheel1_speed--;
				if (wheel1_speed-1 < 0) {
					wheel1_speed = 0;
				}
			}
			hand2->rotation.y = 40;
			wheel1->rotation.y -= wheel1_speed;
			clay1->rotation.y -= wheel1_speed;
			drop_shadow1->position.x = hand1->position.x;
			drop_shadow1->position.z = hand1->position.z;
			if (drop_shadow1->position.x < -580) {
				drop_shadow1->position.y = -900;
			} else {
				drop_shadow1->position.y = -330;
			}
			if (is_colliding(hand1->position, new_vector(10,10,10), clay1->position, new_vector(90,90,90)) == true) {
				//hand1->position.x = -500;
			}


			guVector point_delta={1,1,1};
			guVector up_vector={0,1,0};
			Mtx point_matrix;
			get_transformed_mtx(point_matrix, clay1);
			Mtx inv_point_matrix;
			guMtxInverse(point_matrix, inv_point_matrix);
			//guVector clay_obj_pos = {clay1->position.x, clay1->position.y, clay1->position.z};
			//guVector hand_pos = {hand1->position.x, hand1->position.y, hand1->position.z};

			f32 hand_size = 30;
			for (int i = 0; i < (clay1->model->vertices->size)/3; i++) {
				Vector hand_pos = new_vector(hand1->position.x - (hand_size/2), hand1->position.y - (hand_size/2), hand1->position.z - (hand_size/2));
				guVector clay_coord = {clay1->model->vertices->data[i*3], clay1->model->vertices->data[i*3+1], clay1->model->vertices->data[i*3+2]};
				guVecMultiply(point_matrix, &clay_coord, &clay_coord);
				if (is_colliding(hand_pos, new_vector(hand_size,hand_size,hand_size), new_vector(clay_coord.x, clay_coord.y, clay_coord.z), new_vector(20,20,20))) {
					point_delta = clay_coord;
					//guVecSub(&point_delta, &hand_pos, )
					//guVecSub(&point_delta, &clay_obj_pos, &point_delta);
					//guVecNormalize(&point_delta);
					/*if (sqrt(pow(clay_coord.x,2) + pow(clay_coord.y,2) + pow(clay_coord.z,2)) < sqrt(pow(hand1->position.x,2) + pow(hand1->position.y,2) + pow(hand1->position.z,2))) {
						point_delta.x *= -1;
						point_delta.y *= -1;
						point_delta.z *= -1;
					} */

					guVecAdd(&point_delta, &up_vector, &point_delta);
					guVecMultiply(inv_point_matrix, &point_delta, &point_delta);
					point_delta.x *= -0.03 - (wheel1_speed/WHEEL_SPEED_MAX*0.05);
					point_delta.y *= -0.03 - (wheel1_speed/WHEEL_SPEED_MAX*0.05);
					point_delta.z *= -0.03 - (wheel1_speed/WHEEL_SPEED_MAX*0.05);
					clay1->model->vertices->data[i*3] += (int)point_delta.x;
					clay1->model->vertices->data[i*3+1] += (int)point_delta.y;
					clay1->model->vertices->data[i*3+2] += (int)point_delta.z;
				}
			} 
		} else {
			if (end_timer <= 1.5) {
				end_timer += 0.01;
				if (end_timer > 0.5) {
					clay1->position.z = lerp(-650, -600, end_timer-0.5);
					clay1->position.x = lerp(-300, -250, end_timer-0.5);
					clay1->position.y = lerp(-250, -250, end_timer-0.5);
				}
			} else {
				clay1->rotation.y += 1;
			}
		}
		

		//previous_hand1_pos = hand1->position;

		GX_SetViewport(0,0,rmode->fbWidth,rmode->efbHeight,0,1);
		GX_InvVtxCache();
		GX_InvalidateTexAll();

		set_model_format(projection);
		render_entity(floor, modelmtx, view);
		render_entity(hand1, modelmtx, view);
		render_entity(hand2, modelmtx, view);
		render_entity(wheel1, modelmtx, view);
		render_entity(wheel2, modelmtx, view);
		render_entity(drop_shadow1, modelmtx, view);
		render_entity(clay1, modelmtx, view);
		render_entity(clay2, modelmtx, view);

		set_sprite_format(orthographic);
		time_bar->scale.x = (time/max_time)*300;
		//time_bar->position.x++;
		render_sprite(time_bar, modelmtx, view); 

		GX_DrawDone();

		readyForCopy = GX_TRUE;
		VIDEO_WaitVSync();
	}
	//free_entity(cube);
	free_entity(weird_mesh);
	//free_entity(hand);

	return 0;
}

static void	copy_buffers(u32 count __attribute__ ((unused)))
{
	if (readyForCopy==GX_TRUE) {
		GX_SetZMode(GX_TRUE, GX_LEQUAL,	GX_TRUE);
		GX_SetColorUpdate(GX_TRUE);
		GX_CopyDisp(xfb,GX_TRUE);
		GX_Flush();
		readyForCopy = GX_FALSE;
	}
}

