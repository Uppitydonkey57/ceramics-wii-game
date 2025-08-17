#include "model.h"

/*
struct Model *generate_model(s16 *vertices, s16 *indices, u16 vertices_size, u16 indices_size) {
	struct Model *model = malloc(sizeof(struct Model));
	model->vertices = malloc(sizeof(struct IndexedData));
	model->vertices->size = vertices_size;
	model->vertices->indices_size = indices_size;
	model->vertices->data = malloc(sizeof(s16) * vertices_size);
	memcpy(vertices, model->vertices->data, vertices_size);
	model->vertices->indices = malloc(sizeof(s16) * vertices_size);
	memcpy(indices, model->vertices->indices, vertices_size);
	model->colors = malloc(sizeof(u8) * vertices_size);
	for (u16 i = 0; i < vertices_size; i++) model->colors[i] = 100;
	return model;
}*/

struct Model *generate_model(f32 *vertices, u16 vertices_size, f32 *texture_coords, u16 texture_coords_size) {
	struct Model *model = calloc(sizeof(struct Model), 1);
	model->vertices = calloc(sizeof(struct IndexedData), 1);
	model->texture_coords = calloc(sizeof(struct IndexedData), 1);
	model->vertices->size = vertices_size;
	model->texture_coords->size = texture_coords_size;
	//model->vertices->indices_size = indices_size;
	model->vertices->data = calloc(sizeof(f32), vertices_size);
	for (int i = 0; i < vertices_size; i++) {
		model->vertices->data[i] = vertices[i];
	}
	model->texture_coords->data = calloc(sizeof(f32), texture_coords_size);
	for (int i = 0; i < texture_coords_size; i++) {
		model->texture_coords->data[i] = texture_coords[i];
	}
	model->colors = malloc(vertices_size/3*4*sizeof(u8));
	for (s32 i = 0; i < vertices_size/3*4; i++) {
		model->colors[i] = 255;
	}
	//model->vertices->indices = malloc(sizeof(s16) * vertices_size);
	//memcpy(indices, model->vertices->indices, vertices_size/3*4);
	return model;
}


void set_model(const struct Model *model) {
	//GX_SetArray(GX_VA_POS, model->vertices->data, 3*sizeof(s16));
	//GX_SetArray(GX_VA_CLR0, model->colors, 4*sizeof(u8)); 
}

void free_model(struct Model *model) {
	free(model->vertices->data);
	free(model->vertices->indices);
	free(model->vertices);
	free(model->texture_coords->data);
	//free(model->texture_coords->indices);
	free(model->texture_coords);
	free(model);
}

void render_model(const struct Model *model) {
	for (u16 i = 0; i < (model->vertices->size)/3; i++) {
		GX_Position3f32(model->vertices->data[i*3], model->vertices->data[(i*3)+1], model->vertices->data[(i*3)+2]);
		GX_Color4u8(model->colors[i*4], model->colors[(i*4)+1], model->colors[(i*4)+2], model->colors[(i*4)+3]);
		//GX_Color4u8(255, 255, 255, 255);
		GX_TexCoord2f32(model->texture_coords->data[i*2], model->texture_coords->data[(i*2)+1]);
	}
}

void set_model_format(Mtx44 projection_mtx) {
	GX_LoadProjectionMtx(projection_mtx, GX_PERSPECTIVE);
	GX_ClearVtxDesc();
	GX_SetVtxDesc(GX_VA_POS, GX_DIRECT);
	GX_SetVtxDesc(GX_VA_CLR0, GX_DIRECT);
	GX_SetVtxDesc(GX_VA_TEX0, GX_DIRECT);
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8,	0); 
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
	GX_SetNumChans(1);
	GX_SetNumTexGens(1);
	GX_SetTevOrder(GX_TEVSTAGE0, GX_TEXCOORDNULL, GX_TEXMAP_NULL, GX_COLOR0A0); 
	GX_SetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
	GX_SetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
	//GX_SetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
	GX_SetTevOp(GX_TEVSTAGE0, GX_MODULATE);
	GX_SetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
	GX_SetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
	GX_SetAlphaUpdate(GX_TRUE);
	GX_SetColorUpdate(GX_TRUE);
}
