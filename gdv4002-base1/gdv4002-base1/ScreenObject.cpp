#include "ScreenObject.h"
#include "Engine.h"
#include "CullingManager.h"

ScreenObject::ScreenObject(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->velocity = glm::vec2(0.0f, 0.0f);
	this->isDeleting = false;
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

void ScreenObject::onOffScreen(float wrapx, float wrapy) {
	this->position.x += wrapx;
	this->position.y += wrapy;
}

bool ScreenObject::isColliding(glm::vec2 tarPos, glm::vec2 tarSize) {
	// TODO: improve
	// treats target as a single point in space, doesn't account for size

	glm::vec2 min = this->position - this->size.x / 2.0f;
	glm::vec2 max = this->position + this->size.y / 2.0f;
	return tarPos.x >= min.x && tarPos.y >= min.y
		&& tarPos.x <= max.x && tarPos.y <= max.y;
}

void ScreenObject::destroy() {
	// don't attempt to double free
	if (this->isDeleting) return;
	
	CullingManager::instance->queueObject(this);
	
	this->isDeleting = true;
}