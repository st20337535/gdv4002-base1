#pragma once

#include "Asteroid.h"
#include <random>

class AsteroidManager {
private:
	std::mt19937 rng;
	
	GLuint asteroidTexture = 0;

	float counter = 0.0f;
public:
	static AsteroidManager* instance;

	AsteroidManager();

	void update(double tDelta);
	void spawn();
};
