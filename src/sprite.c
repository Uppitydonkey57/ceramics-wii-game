#include "sprite.h"
#include "textures.h"
#include "textures_tpl.h"

s16 square_vertices[18];
u8 square_colors[24];
u8 square_texture_coords[12];


//struct Texture *generate_texture(s32 tex_id, void *tex_memory, u32 tex_size) {
TPLFile tpl_file;
struct Texture *generate_texture(s32 tex_id) {
	struct Texture *texture = malloc(sizeof(struct Texture));
	TPL_GetTexture(&tpl_file,tex_id,&(texture->texObj));
	GX_InitTexObjFilterMode(&(texture->texObj), GX_NEAR, GX_NEAR);
	//GX_SetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
	return texture;
}

void set_texture(struct Texture *texture) {
	GX_LoadTexObj(&(texture->texObj), GX_TEXMAP0);
}

void init_sprites() {
	TPL_OpenTPLFromMemory(&tpl_file,(void*)textures_tpl,textures_tpl_size);
	square_vertices[0] = 1;
	square_vertices[1] = 1;
	square_vertices[3] = 1;
	square_vertices[4] = -1;
	square_vertices[6] = -1;
	square_vertices[7] = 1;
	square_vertices[9] = 1;
	square_vertices[10] = -1;
	square_vertices[12] = -1;
	square_vertices[13] = -1;
	square_vertices[15] = -1;
	square_vertices[16] = 1;
	//for (int i = 0; i < 24; i++) square_colors[i] = 255;
	square_texture_coords[0] = 1;
	square_texture_coords[1] = 1;
	square_texture_coords[2] = 1;
	square_texture_coords[5] = 1;
	square_texture_coords[6] = 1;
	square_texture_coords[11] = 1;
}

void set_sprite_format(Mtx44 projection_mtx) {
	GX_LoadProjectionMtx(projection_mtx, GX_ORTHOGRAPHIC);
	GX_ClearVtxDesc();
	GX_SetVtxDesc(GX_VA_POS, GX_INDEX8);
	GX_SetVtxDesc(GX_VA_CLR0, GX_INDEX8);
	GX_SetVtxDesc(GX_VA_TEX0, GX_INDEX8);
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8,	0); 
	GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
	GX_SetNumChans(1);
	GX_SetNumTexGens(1);
	GX_SetArray(GX_VA_POS, square_vertices, 3*sizeof(s16));
	GX_SetArray(GX_VA_CLR0, square_colors, 4*sizeof(u8));
	GX_SetArray(GX_VA_TEX0, square_texture_coords, 2*sizeof(u8));
	//GX_SetTevOrder(GX_TEVSTAGE0, GX_TEXCOORDNULL, GX_TEXMAP_NULL, GX_COLOR0A0); 
	GX_SetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
	GX_SetTevOp(GX_TEVSTAGE0, GX_REPLACE);
	GX_SetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
	GX_SetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
	GX_SetAlphaUpdate(GX_TRUE);
	GX_SetColorUpdate(GX_TRUE);
}

void render_sprite(struct Sprite *sprite, Mtx model_mtx, Mtx view) {
	guMtxIdentity(model_mtx);
	guVector axis_vec_z = {0,0,1};
	guMtxRotAxisDeg(model_mtx, &axis_vec_z, sprite->rotation);
	guMtxScaleApply(model_mtx, model_mtx, sprite->scale.x,sprite->scale.y,1); 
	guMtxTransApply(model_mtx, model_mtx, sprite->position.x,sprite->position.y,-50); 
	guMtxConcat(view,model_mtx,model_mtx);
	GX_LoadPosMtxImm(model_mtx,	GX_PNMTX0);
	set_texture(sprite->texture);
	GX_Begin(GX_TRIANGLES, GX_VTXFMT0, 6);
	for (u8 i = 0; i < 6; i++) {
		GX_Position1x8(i);
		GX_Color1x8(i);
		GX_TexCoord1x8(i);
	}
	GX_End();
	
}

struct Sprite *generate_sprite(struct Texture *texture, enum PassMethod texture_storage_method, Vector2 position, Vector2 scale, float rotation) {
	struct Sprite *sprite = malloc(sizeof(struct Sprite)); 
	if (texture_storage_method == PASS_BY_COPY) {
		sprite->texture = malloc(sizeof(struct Texture));
		sprite->texture->texObj = texture->texObj;
	} else if (texture_storage_method == PASS_BY_REFERENCE) {
		sprite->texture = texture;
	}
	sprite->position = position;
	sprite->scale = scale;
	return sprite;
}

void free_sprite(struct Sprite *sprite) {
	if (sprite->texture_storage_method == PASS_BY_COPY) {
		free_texture(sprite->texture);
	}
	free(sprite);
}
void free_texture(struct Texture *texture) {
	free(texture);
}
