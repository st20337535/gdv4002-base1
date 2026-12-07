#include "ScreenObject.h"
#include "Engine.h"

ScreenObject::ScreenObject(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	glm::ivec2 hitSize = glm::ivec2(1.0f, 1.0f)
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->velocity = glm::vec2(0.0f, 0.0f);
	this->hitSize = hitSize;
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
		this->onOffScreen(planeWidth, 0.0f);
	else if (this->position.x > xBound)
		this->onOffScreen(-planeWidth, 0.0f);

	if (this->position.y < -yBound)
		this->onOffScreen(0.0f, planeHeight);
	else if (this->position.y > yBound)
		this->onOffScreen(0.0f, -planeHeight);
}

bool ScreenObject::isColliding(glm::vec2 tarPos, glm::vec2 tarSize) {
	// TODO: improve
	
	float viewWidth = getViewplaneWidth();
	float viewHeight = getViewplaneWidth();

	glm::vec2 bounds = glm::vec2(
		this->size.x * (float)this->hitSize.x / viewWidth,
		this->size.y * (float)this->hitSize.y / viewHeight
	);

	glm::vec2 min = this->position - bounds / 2.0f;
	glm::vec2 max = this->position + bounds / 2.0f;
	return tarPos.x >= min.x && tarPos.y >= min.y
		&& tarPos.x <= max.x && tarPos.y <= max.y;
}

void ScreenObject::onOffScreen(float wrapx, float wrapy) {
	this->position.x += wrapx;
	this->position.y += wrapy;
}