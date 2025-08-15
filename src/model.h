#ifndef MODEL
#define MODEL
#include <malloc.h>
#include <ogcsys.h>
#include <gccore.h>
#include <string.h>

struct IndexedData {
	f32 *data;
	s16 *indices;
	u16 size;
	u16 indices_size;
};

struct Model {
	struct IndexedData *vertices;
	struct IndexedData *texture_coords;
	u8 *colors;
};

struct Model *generate_model(f32 *vertices, u16 vertices_size, f32 *texture_coords, u16 texture_coords_size);
void free_model(struct Model *model);
void set_model(const struct Model *model);
void set_model_format(Mtx44 projection_mtx);
void render_model(const struct Model *model);
#endif
