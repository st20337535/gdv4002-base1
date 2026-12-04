#include "Bullet.h"
#include "Engine.h"
#include "CullingManager.h"

// Spawning logic & management

void spawnBullet(glm::vec2 position, float orientation) {
	const float speed = 2.0f;
	
	// Calculate velocity

	float vX = cosf(orientation) * speed;
	float vY = sinf(orientation) * speed;
	glm::vec2 initVelocity = glm::vec2(vX, vY);
	
	// Create bullet object

	Bullet* bullet = new Bullet(
		position,
		orientation,
		glm::vec2(0.05f, 0.05f),
		0,
		initVelocity
	);

	addObject("bullet", bullet);
}

// Class implementation

Bullet::Bullet(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	glm::vec2 initVelocity
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->velocity = initVelocity;
}

void Bullet::update(double tDelta) {
	// integrate to get new position
	this->position += this->velocity * (float)tDelta;

	// delete bullet when it's off-screen

	float xBound = getViewplaneWidth() * 1.2f / 2.0f;
	float yBound = getViewplaneHeight() * 1.2f / 2.0f;

	if (
		this->position.x < -xBound
		|| this->position.y < -yBound
		|| this->position.x > xBound
		|| this->position.y > yBound
	) {
		// schedule deletion, don't want to do this while the object is being accessed/iterated over
		CullingManager::instance->queueObject(this);
	}
}
