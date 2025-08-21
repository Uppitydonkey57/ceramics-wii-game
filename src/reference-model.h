#ifndef REFERENCE_MODEL
#include <ogcsys.h>
#include <malloc.h>
#include <math.h>
#include <stdlib.h>
#include "model.h"
#define REFERENCE_MODEL
/*#define VERTICES_PER_RING 50
#define RING_COUNT 20
#define RING_DELTA 30
#define POWER_SERIES_TERMS 10*/
#define VERTICES_PER_RING 15
#define RING_COUNT 4
#define RING_DELTA 5
#define POWER_SERIES_TERMS 10
f32 get_power_series(f32 x, u8 *power_array, u8 power_count);
struct Model *generate_reference_model();
#endif
