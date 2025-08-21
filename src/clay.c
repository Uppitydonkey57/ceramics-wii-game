#include "clay.h"

void mold_clay(struct Entity *clay, struct Entity *hand, f32 wheel_speed, bool should_extrude) {
	guVector point_delta={1,1,1};
	guVector up_vector={0,1,0};
	Mtx point_matrix;
	get_transformed_mtx(point_matrix, clay);
	Mtx inv_point_matrix;
	guMtxInverse(point_matrix, inv_point_matrix);
	//guVector clay_obj_pos = {clay->position.x, clay->position.y, clay->position.z};
	//guVector hand_pos = {hand->position.x, hand->position.y, hand->position.z};

	f32 hand_size = 30;
	guVector hand_pos = {hand->position.x - (hand_size/2), hand->position.y - (hand_size/2), hand->position.z - (hand_size/2)};
	for (int i = 0; i < (clay->model->vertices->size)/3; i++) {
		//Vector hand_pos_vec = new_vector(hand->position.x - (hand_size/2), hand->position.y - (hand_size/2), hand->position.z - (hand_size/2));
		guVector clay_coord = {clay->model->vertices->data[i*3], clay->model->vertices->data[i*3+1], clay->model->vertices->data[i*3+2]};
		guVecMultiply(point_matrix, &clay_coord, &clay_coord);
		guVector distance_vec = {clay_coord.x-hand_pos.x,clay_coord.y-hand_pos.y,clay_coord.z-hand_pos.z};
		//guVecSub(&clay_coord,&hand_pos,&distance_vec);
		//if (is_colliding(hand_pos_vec, new_vector(hand_size,hand_size,hand_size), new_vector(clay_coord.x, clay_coord.y, clay_coord.z), new_vector(20,20,20))) {
		f32 distance_magnitude = sqrt(pow(distance_vec.x,2)+pow(distance_vec.y,2)+pow(distance_vec.z,2));
		if (distance_magnitude < hand_size) {
			point_delta = clay_coord;
			//guVecSub(&point_delta, &hand_pos, )
			//guVecSub(&point_delta, &clay_obj_pos, &point_delta);
			//guVecNormalize(&point_delta);
			/*if (sqrt(pow(clay_coord.x,2) + pow(clay_coord.y,2) + pow(clay_coord.z,2)) < sqrt(pow(hand->position.x,2) + pow(hand->position.y,2) + pow(hand->position.z,2))) {
				point_delta.x *= -1;
				point_delta.y *= -1;
				point_delta.z *= -1;
			} */

			guVecAdd(&point_delta, &up_vector, &point_delta);
			guVecMultiply(inv_point_matrix, &point_delta, &point_delta);
			point_delta.x *= -0.03 - (wheel_speed/WHEEL_SPEED_MAX*0.05);
			point_delta.y *= -0.03 - (wheel_speed/WHEEL_SPEED_MAX*0.05);
			point_delta.z *= -0.03 - (wheel_speed/WHEEL_SPEED_MAX*0.05);
			if (!should_extrude) {
				clay->model->vertices->data[i*3]	+= (int)point_delta.x;
				clay->model->vertices->data[i*3+1]	+= (int)point_delta.y;
				clay->model->vertices->data[i*3+2]	+= (int)point_delta.z;
			} else {
				clay->model->vertices->data[i*3]	-= (int)point_delta.x;
				clay->model->vertices->data[i*3+1]	-= (int)point_delta.y;
				clay->model->vertices->data[i*3+2]	-= (int)point_delta.z;
			}
		}
	} 
}

void end_sequence(struct Entity *clay, f32 time, f32 start_x, f32 end_x) {
	if (time <= 1.3) {
		if (time > 0.2) {
			clay->position.z = lerp(-650, -600, time-0.3);
			clay->position.x = lerp(start_x, end_x, time-0.3);
			clay->position.y = lerp(-250, -250, time-0.3);
		}
	} else {
		clay->rotation.y += 1;
	}
}

