#ifndef PARTICLE_SYSTEM
#include "utils.h"
#include "sprite.h"
#include "ogcsys.h"
#define PARTICLE_SYSTEM
struct Particle {
	struct Texture texture;
	int time_passed;
	int lifetime;
	float rotation_velocity;
	float rotational_acceleration;
	Vector2 size_change_velocity;
	Vector position;
	Vector velocity;
	Vector acceleration;
};
void add_particle(struct Particle *particle_system, struct Texture texture, Vector position, float rotation_velocity, float rotation_acceleration, Vector2 size_change_velocity, Vector velocity, Vector acceleration);
void update_particle_system(struct Particle *particle_system);
#endif
