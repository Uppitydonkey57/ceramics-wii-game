#include "utils.h"

Vector new_vector(float x, float y, float z) {
	Vector vector = {x,y,z};
	return vector;
}

Vector2 new_vector2(float x, float y) {
	Vector2 vector;
	vector.x = x;
	vector.y = y;
	return vector;
}
bool is_colliding(Vector point1, Vector scale1, Vector point2, Vector scale2) {
	return (point1.x < point2.x + scale2.x && point1.x + scale1.x > point2.x &&
			point1.y < point2.y + scale2.y && point1.y + scale1.y > point2.y &&
			point1.z < point2.z + scale2.z && point1.z + scale1.z > point2.z);
}
/*
   player1.x < player2.x + player2.width &&
    player1.x + player1.width > player2.x &&
    player1.y < player2.y + player2.height &&
    player1.y + player1.height > player2.y
 */
