#include "AsteroidManager.h"
#include "Engine.h"

// Singleton

AsteroidManager* AsteroidManager::instance = nullptr;

// AsteroidManager impl

AsteroidManager::AsteroidManager() {
	std::random_device rd;
	this->rng = std::mt19937(rd());
}

void AsteroidManager::update(double tDelta) {
	this->counter += (float)tDelta;
	
	int asteroidCt = getObjectCounts(ASTEROID_ID);

	// don't try to spawn more asteroids if too many are on screen
	if (asteroidCt >= ASTEROID_MAX) return;

	// spawn timer scales with number of asteroids currently on screen
	float timeToNextSpawn = 0.5f + 5.0f * (float)ceil(asteroidCt / 5);

	// don't do anything until timer elapses
	if (this->counter <= timeToNextSpawn) return;
	
	this->spawn();
	this->counter = 0.0f;
}

void AsteroidManager::spawn() {
	if (getObjectCounts(ASTEROID_ID) >= ASTEROID_MAX) {
		printf("Max number of asteroids reached, can't spawn more\n");
		return;
	}

	// Setup distributions

	auto normDist = std::uniform_real_distribution<float>(-1.0f, 1.0f);

	auto sizeDist = std::uniform_real_distribution<float>(0.15f, 0.3f);
	auto speedDist = std::uniform_real_distribution<float>(0.5f, 2.0f);
	
	// Randomise orientation
	
	float orientation = glm::radians(normDist(this->rng) * 180.0f);

	// Randomise position

	float width = getViewplaneWidth() / 2.0f;
	float height = getViewplaneHeight() / 2.0f;

	float inverse = orientation + glm::radians(180.0f);
	inverse += glm::radians(normDist(this->rng) * 45.0f); // offset angle so it doesn't aim straight for the origin
	
	float length = sqrtf(powf(width, 2) + powf(height, 2));
	float pX = glm::clamp(cosf(inverse) * length, -width, width);
	float pY = glm::clamp(sinf(inverse) * length, -height, height);
	glm::vec2 position = glm::vec2(pX, pY);

	// Randomise size

	float size = sizeDist(this->rng);

	// Randomise linear velocity
	
	float speed = speedDist(this->rng);
	float vX = cosf(orientation) * speed;
	float vY = sinf(orientation) * speed;
	glm::vec2 initVelocity = glm::vec2(vX, vY);

	// Randomise rotational velocity
	
	float angularVelocity = glm::radians(normDist(this->rng) * 60.0f);
	
	// Create asteroid object

	if (this->asteroidTexture == 0) // cache texture
		this->asteroidTexture = loadTexture("Resources\\Textures\\mcblock01.png", TextureProperties::NearestFilterTexture());

	Asteroid* asteroid = new Asteroid(
		position,
		orientation,
		glm::vec2(size, size),
		this->asteroidTexture,
		initVelocity,
		angularVelocity
	);
	
	addObject(ASTEROID_ID, asteroid);
}