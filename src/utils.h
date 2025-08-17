#ifndef UTILS
#define UTILS
#include <ogcsys.h>
#include <gccore.h>
enum PassMethod {
	PASS_BY_REFERENCE,
	PASS_BY_COPY
};
struct Vector {
	float x;
	float y;
	float z;
} typedef Vector;
Vector new_vector(float x, float y, float z);
struct Vector2 {
	float x;
	float y;
} typedef Vector2;
struct Color {
	u8 r;
	u8 g;
	u8 b;
	u8 a;
} typedef Color;
Vector2 new_vector2(float x, float y);
bool is_colliding(Vector point1, Vector scale1, Vector point2, Vector scale2);
f32 lerp(f32 a, f32 b, f32 t);
#endif
