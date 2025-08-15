#include "entity.h"

struct Entity *generate_entity(struct Model *model, enum PassMethod model_storage_method, struct Texture *texture, enum PassMethod texture_storage_method, Vector position, Vector scale, Vector rotation) {
	struct Entity *entity = malloc(sizeof(struct Entity));
	if (model_storage_method == PASS_BY_REFERENCE) {
		entity->model = model;
	} else if (model_storage_method == PASS_BY_COPY) {
		entity->model = generate_model(model->vertices->data, model->vertices->size, model->texture_coords->data, model->texture_coords->size);
	}

	if (model_storage_method == PASS_BY_REFERENCE) {
		entity->texture = texture;
	} else if (model_storage_method == PASS_BY_COPY) {
		entity->texture = malloc(sizeof(struct Texture));
		entity->texture->texObj = texture->texObj;
	}

	entity->position = position;
	entity->scale = scale;
	entity->rotation = rotation;
	entity->model_storage_method = model_storage_method;
	entity->texture_storage_method = texture_storage_method;
	return entity;
}

void free_entity(struct Entity *entity) {
	if (entity->model_storage_method == PASS_BY_COPY) {
		free_model(entity->model);
	}
	if (entity->texture_storage_method == PASS_BY_COPY) {
		free_texture(entity->texture);
	}
	free(entity);
}

struct Entity **generate_entity_data() {
	struct Entity **entities = malloc(ENTITY_SIZE * sizeof(struct Entity*));
	for (int i = 0; i < ENTITY_SIZE; i++) entities[i] = NULL;
	return entities;
}

struct Entity *add_entity(struct Entity **entity_list, u8 *entity_count, struct Entity *new_entity) {
	(*entity_count)++;
	u8 entity_iterator = 0;
	while (entity_iterator < ENTITY_SIZE) {
		if (entity_list[entity_iterator] == NULL) {
			entity_list[entity_iterator] = new_entity;
			break;
		}
		entity_list[entity_iterator] = new_entity;
		entity_iterator++;
	}
	return new_entity;
}

void render_entity(struct Entity *entity, Mtx modelmtx, Mtx view) {
	set_model(entity->model);
	guMtxIdentity(modelmtx);
	guVector axis_vec_x = {1,0,0};
	guMtxRotAxisDeg(modelmtx, &axis_vec_x, entity->rotation.x);
	guVector axis_vec_z = {0,0,1};
	guMtxRotAxisDeg(modelmtx, &axis_vec_z, entity->rotation.z);
	guVector axis_vec_y = {0,1,0};
	guMtxRotAxisDeg(modelmtx, &axis_vec_y, entity->rotation.y);
	guMtxScaleApply(modelmtx, modelmtx, entity->scale.x,entity->scale.y,entity->scale.z); 
	guMtxTransApply(modelmtx, modelmtx, entity->position.x,entity->position.y,entity->position.z); 
	guMtxConcat(view,modelmtx,modelmtx);
	GX_LoadPosMtxImm(modelmtx,	GX_PNMTX0);
	if (entity->texture != NULL)
		set_texture(entity->texture);

	GX_Begin(GX_TRIANGLES, GX_VTXFMT0, (entity->model->vertices->size)/3);

	render_model(entity->model);

	GX_End();
}

void get_transformed_mtx(Mtx out_matrix, const struct Entity *entity) { 
	guMtxIdentity(out_matrix);
	guVector axis_vec_x = {1,0,0};
	guMtxRotAxisDeg(out_matrix, &axis_vec_x, entity->rotation.x);
	guVector axis_vec_z = {0,0,1};
	guMtxRotAxisDeg(out_matrix, &axis_vec_z, entity->rotation.z);
	guVector axis_vec_y = {0,1,0};
	guMtxRotAxisDeg(out_matrix, &axis_vec_y, entity->rotation.y);
	guMtxScaleApply(out_matrix, out_matrix, entity->scale.x,entity->scale.y,entity->scale.z); 
	guMtxTransApply(out_matrix, out_matrix, entity->position.x,entity->position.y,entity->position.z); 
}

void remove_entity_ptr(struct Entity **entity_list, u8 *entity_count, struct Entity *entity) {
	for (u8 i = 0; i < ENTITY_SIZE; i++) {
		if (entity_list[i] == entity) { 
			free_entity(entity);
			entity_list[i] = NULL;
			(*entity_count)--;
		}
	}
}

void remove_entity_index(struct Entity **entity_list, u8 *entity_count, u8 index) {
	(*entity_count)--;
	entity_list[index] = NULL;
	free_entity(entity_list[index]);
}

void free_entity_data(struct Entity **entity_list, u8 *entity_count) {
	for (int i = 0; i < ENTITY_SIZE; i++) {
		free_entity(entity_list[i]);
	}
	free(entity_list);
}

