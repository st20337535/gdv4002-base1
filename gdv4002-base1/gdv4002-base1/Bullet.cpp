#include "Bullet.h"
#include "Engine.h"
#include "Asteroid.h"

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
) : ScreenObject(initPosition, initOrientation, initSize, initTextureID) {
	this->velocity = initVelocity;
}

void Bullet::onUpdate(double tDelta) {
	GameObjectCollection asteroids = getObjectCollection(ASTEROID_ID);
	for (int i = 0; i < asteroids.objectCount; i++) {
		Asteroid* asteroid = (Asteroid*)asteroids.objectArray[i];
		if (asteroid == nullptr) continue;

		if (asteroid->isColliding(this->position, this->size)) {
			this->destroy();
			asteroid->destroy();
		}
	}
}

void Bullet::onOffScreen(float wrapx, float wrapy) {
	// schedule deletion, don't want to do this while the object is being accessed/iterated over
	this->destroy();
}
