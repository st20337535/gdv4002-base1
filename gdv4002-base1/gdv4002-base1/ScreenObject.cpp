#include "ScreenObject.h"
#include "Engine.h"

ScreenObject::ScreenObject(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float mass
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->mass = mass;
	this->velocity = glm::vec2(0.0f, 0.0f);
}

void ScreenObject::update(double tDelta) {
	// call derived class update handler
	this->onUpdate(tDelta);
	
	// integrate to get new position
	this->position += this->velocity * (float)tDelta;
	
	// wrap this object's position around the screen

	float planeWidth = getViewplaneWidth() * 1.2f;
	float planeHeight = getViewplaneHeight() * 1.2f;

	float xBound = planeWidth / 2.0f;
	float yBound = planeHeight / 2.0f;

	if (this->position.x < -xBound)
		this->position.x += planeWidth;
	else if (this->position.x > xBound)
		this->position.x -= planeWidth;

	if (this->position.y < -yBound)
		this->position.y += planeHeight;
	else if (this->position.y > yBound)
		this->position.y -= planeHeight;
}

void ScreenObject::onUpdate(double tDelta) {}