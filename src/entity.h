#ifndef ENTITY
#define ENTITY
#define ENTITY_SIZE 200
#include <malloc.h>
#include <ogcsys.h>
#include "model.h"
#include "sprite.h"
#include "utils.h"
struct Entity {
	struct Model *model;
	struct Texture *texture;
	Vector position;
	Vector scale;
	Vector rotation;
	enum PassMethod model_storage_method;
	enum PassMethod texture_storage_method;
};
struct Entity *generate_entity(struct Model *model, enum PassMethod model_storage_method, struct Texture *texture, enum PassMethod texture_storage_method, Vector position, Vector scale, Vector rotation);
void free_entity(struct Entity *entity);

struct Entity **generate_entity_data();
struct Entity *add_entity(struct Entity **entity_list, u8 *entity_count, struct Entity *new_entity);
void render_entity(struct Entity *entity, Mtx modelmtx, Mtx view);
void remove_entity_ptr(struct Entity **entity_list, u8 *entity_count, struct Entity *entity);
void remove_entity_index(struct Entity **entity_list, u8 *entity_count, u8 index);
void free_entity_data(struct Entity **entity_list, u8 *entity_count);
void get_transformed_mtx(Mtx out_matrix, const struct Entity *entity);
#endif 
