#ifndef CLAY
#define CLAY
#include <ogcsys.h>
#include <gccore.h>
#include <math.h>
#include "entity.h"
#define WHEEL_SPEED_MAX 100
void mold_clay(struct Entity *clay, struct Entity *hand, f32 wheel_speed, bool should_extrude);
void end_sequence(struct Entity *clay, f32 time, f32 start_x, f32 end_x);
#endif
