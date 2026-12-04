#include "Bullet.h"
#include "Engine.h"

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

void cullBullets() {
	GameObjectCollection bullets = getObjectCollection("bullet");

	for (int i = 0; i < bullets.objectCount; i++) {
		Bullet* bullet = (Bullet*)bullets.objectArray[i];
		if (bullet != nullptr && bullet->shouldCull())
			deleteObject(bullet);
	}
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
	this->canDelete = false;
}

void Bullet::update(double tDelta) {
	// integrate to get new position
	this->position += this->velocity * (float)tDelta;

	// delete bullet when it's off-screen

	float xBound = getViewplaneWidth() / 2.0f;
	float yBound = getViewplaneHeight() / 2.0f;

	if (
		this->position.x < -xBound
		|| this->position.y < -yBound
		|| this->position.x > xBound
		|| this->position.y > yBound
	) {
		// schedule deletion, don't want to do this while the object is being accessed/iterated over
		this->canDelete = true;
	}
}

bool Bullet::shouldCull() {
	return this->canDelete;
}