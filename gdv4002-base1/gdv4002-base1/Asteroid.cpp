#include "Asteroid.h"
#include "Engine.h"
#include <iostream>
#include <format>

// Spawning logic & management

static const int ASTEROIDS_MAX = 100;
static Asteroid* asteroids[ASTEROIDS_MAX] = { nullptr };

static GLuint asteroidTexture;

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

	float inverse = orientation + glm::radians(180.0f);
	inverse += glm::radians((float)(rand() % 90) - 45.0f); // offset angle so it doesn't aim straight for the origin

	float width = getViewplaneWidth() / 2.0f;
	float height = getViewplaneHeight() / 2.0f;
	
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
	
	// Create asteroid

	if (asteroidTexture == 0) // cache texture
		asteroidTexture = loadTexture("Resources\\Textures\\mcblock01.png", TextureProperties::NearestFilterTexture());

	Asteroid* asteroid = new Asteroid(
		position,
		orientation,
		glm::vec2(size, size),
		asteroidTexture,
		size,
		initVelocity,
		angularVelocity
	);
	
	addObject("asteroid", asteroid);
}

// Class implementation

Asteroid::Asteroid(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float initMass,
	glm::vec2 initVelocity,
	float angularVelocity
) : ScreenObject(initPosition, initOrientation, initSize, initTextureID, initMass) {
	this->velocity = initVelocity;
	this->angularVelocity = angularVelocity;
}

void Asteroid::onUpdate(double tDelta) {
	this->orientation += this->angularVelocity * (float)tDelta;
}