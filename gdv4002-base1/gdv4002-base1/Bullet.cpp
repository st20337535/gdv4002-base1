#include "Bullet.h"

Bullet::Bullet(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {}

void Bullet::update(double tDelta) {
	
}