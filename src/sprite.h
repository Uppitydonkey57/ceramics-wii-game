#ifndef SPRITE
#define SPRITE
#include <stdlib.h>
#include <ogcsys.h>
#include <ogc/tpl.h>
#include "utils.h"
// page 73
struct Texture {
	//TPLPalHeader tpl;
	GXTexObj texObj;
};
struct Sprite {
	struct Texture *texture;
	Vector2 position;
	Vector2 scale;
	float rotation;
	enum PassMethod texture_storage_method;
};
//struct Texture *generate_texture(TPLPalHeader tpl);
struct Texture *generate_texture(s32 tex_id);
void set_texture(struct Texture *texture);
void init_sprites();
void set_sprite_format(Mtx44 projection_mtx);
void render_sprite(struct Sprite *sprite, Mtx model_mtx, Mtx view);
struct Sprite *generate_sprite(struct Texture *texture, enum PassMethod texture_storage_method, Vector2 position, Vector2 scale, float rotation);
void free_sprite(struct Sprite *sprite);
void free_texture(struct Texture *texture);
extern s16 square_vertices[18];
extern u8 square_colors[24];
extern u8 square_texture_coords[12];
extern TPLFile tpl_file;
/*float texture_coords[12] = {
	1.0f, 1.0f,   // top right
	1.0f, 0.0f,   // bottom right
	0.0f, 1.0f,    // top left 
	1.0f, 0.0f,   // bottom right
	0.0f, 0.0f,   // bottom left
	0.0f, 1.0f    // top left 
};*/
/*s16 square_vertices[18] = {
    // first triangle
     1,  1, 0,  // top right
     1, -1, 0,  // bottom right
    -1,  1, 0,  // top left 
    // second triangle
     1, -1, 0,  // bottom right
    -1, -1, 0,  // bottom left
    -1,  1, 0   // top left
};*/

#endif
