#include "Asteroid.h"
#include "Engine.h"

// Class implementation

Asteroid::Asteroid(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	glm::vec2 initVelocity,
	float angularVelocity
) : ScreenObject(
	initPosition,
	initOrientation,
	initSize,
	initTextureID
) {
	this->velocity = initVelocity;
	this->angularVelocity = angularVelocity;
}

void Asteroid::onUpdate(double tDelta) {
	// integrate to get new orientation
	this->orientation += this->angularVelocity * (float)tDelta;
}