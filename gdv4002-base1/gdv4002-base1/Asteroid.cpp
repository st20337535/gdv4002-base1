#include "Asteroid.h"
#include "Engine.h"
#include "CullingManager.h"
#include "Bullet.h"

// Spawning logic & management

static const glm::ivec2 TEXTURE_SIZE(8, 8);

static const int ASTEROIDS_MAX = 100;
static Asteroid* asteroids[ASTEROIDS_MAX] = { nullptr };

static Texture* asteroidTexture;

void spawnAsteroid() {
	int index = 0;
	while (index < ASTEROIDS_MAX && asteroids[index] != nullptr)
		index++;

	if (index >= ASTEROIDS_MAX) {
		printf("Max number of asteroids reached, can't spawn more\n");
		return;
	}

	// Randomise orientation

	float orientation = glm::radians((float)(rand() % 360)) - glm::radians(180.0f);

	// Randomise position

	float width = getViewplaneWidth() / 2.0f;
	float height = getViewplaneHeight() / 2.0f;

	float inverse = orientation + glm::radians(180.0f);
	inverse += glm::radians((float)(rand() % 90) - 45.0f); // offset angle so it doesn't aim straight for the origin
	
	float length = sqrtf(powf(width, 2) + powf(height, 2));
	float pX = glm::clamp(cosf(inverse) * length, -width, width);
	float pY = glm::clamp(sinf(inverse) * length, -height, height);
	glm::vec2 position = glm::vec2(pX, pY);

	// Randomise size

	const float maxSize = 0.25f;
	const float minSize = 0.1f;
	float size = minSize + (maxSize - minSize) * (float)rand() / (float)RAND_MAX;

	// Randomise linear velocity

	const float maxSpeed = 2.0f;
	const float minSpeed = 0.5f;
	float speed = minSpeed + (maxSpeed - minSpeed) * (float)rand() / (float)RAND_MAX;

	float vX = cosf(orientation) * speed;
	float vY = sinf(orientation) * speed;
	glm::vec2 initVelocity = glm::vec2(vX, vY);

	// Randomise rotational velocity
	
	float angularVelocity = glm::radians((float)(rand() % 120)) - glm::radians(60.0f);
	
	// Create asteroid object

	if (asteroidTexture == nullptr) // cache texture
		asteroidTexture = loadTexture("Resources\\Textures\\mcblock01.png", TextureProperties::NearestFilterTexture());

	Asteroid* asteroid = new Asteroid(
		position,
		orientation,
		glm::vec2(size, size),
		asteroidTexture,
		initVelocity,
		angularVelocity,
		TEXTURE_SIZE
	);
	
	addObject("asteroid", asteroid);
}

// Class implementation

Asteroid::Asteroid(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	Texture* initTexture,
	glm::vec2 initVelocity,
	float angularVelocity,
	glm::ivec2 _hitSize
) : ScreenObject(
	initPosition,
	initOrientation,
	initSize,
	initTexture,
	_hitSize
) {
	this->velocity = initVelocity;
	this->angularVelocity = angularVelocity;
}

void Asteroid::onUpdate(double tDelta) {
	// integrate to get new orientation
	this->orientation += this->angularVelocity * (float)tDelta;

	// collide with bullets

	GameObjectCollection bullets = getObjectCollection("bullet");
	for (int i = 0; i < bullets.objectCount; i++) {
		Bullet* bullet = (Bullet*)bullets.objectArray[i];
		if (bullet == nullptr) continue;

		if (this->isColliding(bullet->position, bullet->size)) {
			CullingManager::instance->queueObject(this);
			CullingManager::instance->queueObject(bullet);
		}
	}
}