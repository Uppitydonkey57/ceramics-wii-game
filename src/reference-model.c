#include "reference-model.h"

f32 get_power_series(f32 x, u8 *power_array, u8 power_count) {
	f32 y = 0;
	for (int i = 0; i < power_count; i++) {
		int factorial = 1;
		for (int n = 2; n < power_array[i]; n++) { 
			factorial *= n;
		}
		y += pow(x, power_array[i])/factorial;
	}
	return y;
}

struct Model *generate_reference_model() {
	// 50 points per ring with 20 rings, make sys editable though
	f32 vertices[VERTICES_PER_RING*RING_COUNT*3];
	f32 vertices_connected[VERTICES_PER_RING*RING_COUNT*3*6];
	u8 power_array[POWER_SERIES_TERMS];
	for (int i = 0; i < POWER_SERIES_TERMS; i++) {
		power_array[i] = rand() % 10;
	}
	for (int r = 0; r < RING_COUNT; r++) {
		for (int v = 0; v < VERTICES_PER_RING; v++) {
			f32 function_y = get_power_series(r*RING_DELTA/100, power_array, POWER_SERIES_TERMS);
			/*vertices[r*RING_COUNT+v*3] = function_y;
			vertices[r*RING_COUNT+v*3+1] = r*RING_DELTA;
			vertices[r*RING_COUNT+v*3+2] = function_y;*/
			/*vertices[r*RING_COUNT+v*3] = 40;
			vertices[r*RING_COUNT+v*3+1] = r*RING_DELTA;
			vertices[r*RING_COUNT+v*3+2] = 40;*/
			vertices[(r*RING_COUNT+v)*3] = 100*cos((v/VERTICES_PER_RING)*2*3.141F);//*function_y;
			vertices[(r*RING_COUNT+v)*3+1] = r*RING_DELTA;
			vertices[(r*RING_COUNT+v)*3+2] = 100*sin((v/VERTICES_PER_RING)*2*3.141F);//*function_y;
		}
	}
	
	int final_vertex_index = 0;
	for (int r = 0; r < RING_COUNT; r++) {
		for (int v = 0; v < VERTICES_PER_RING; v++) {
			if (r != RING_COUNT-1) continue;

			f32 point0[3];
			f32 point1[3];
			f32 point2[3];
			f32 point3[3];

			point0[0] = vertices[(r*RING_COUNT+v)*3];
			point0[1] = vertices[(r*RING_COUNT+v)*3+1];
			point0[2] = vertices[(r*RING_COUNT+v)*3+2];

			point1[0] = vertices[(r*RING_COUNT+v)*3+3];
			point1[1] = vertices[(r*RING_COUNT+v)*3+4];
			point1[2] = vertices[(r*RING_COUNT+v)*3+5];

			point2[0] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3];
			point2[1] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3+1];
			point2[2] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3+2];

			point3[0] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3+3];
			point3[1] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3+4];
			point3[2] = vertices[(r*RING_COUNT+VERTICES_PER_RING+v)*3+5];

			for (int i = 0; i < 3; i++) {
				vertices_connected[final_vertex_index+i]	= point0[i];
				vertices_connected[final_vertex_index+i+3]	= point1[i];
				vertices_connected[final_vertex_index+i+6]	= point3[i];
				vertices_connected[final_vertex_index+i+9]	= point0[i];
				vertices_connected[final_vertex_index+i+12] = point2[i];
				vertices_connected[final_vertex_index+i+15] = point3[i];
			}
			final_vertex_index += 18;
		}
	}
	f32 texture_coords[VERTICES_PER_RING*RING_COUNT*2*6];
	for (int i = 0; i < VERTICES_PER_RING*RING_COUNT*2*6; i++) {
		texture_coords[i] = (i % 2 == 0) ? 0.77F : 0.5F;
	} 
	return generate_model(vertices_connected, VERTICES_PER_RING*RING_COUNT*3*6, texture_coords, VERTICES_PER_RING*RING_COUNT*2*6);
	//return generate_model(vertices, VERTICES_PER_RING*RING_COUNT*3, texture_coords, VERTICES_PER_RING*RING_COUNT*2*6);
}

