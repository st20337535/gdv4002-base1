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
		nullptr,
		initVelocity
	);

	addObject("bullet", bullet);
}

// Class implementation

Bullet::Bullet(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	Texture* initTexture,
	glm::vec2 initVelocity
) : ScreenObject(initPosition, initOrientation, initSize, initTexture, initSize) {
	this->velocity = initVelocity;
}

void Bullet::onOffScreen(float wrapx, float wrapy) {
	// schedule deletion, don't want to do this while the object is being accessed/iterated over
	CullingManager::instance->queueObject(this);
}
