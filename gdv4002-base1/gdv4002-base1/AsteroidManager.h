#pragma once

#include "Asteroid.h"
#include <random>

class AsteroidManager {
private:
	std::mt19937 rng;
	
	GLuint asteroidTexture = 0;
public:
	static AsteroidManager* instance;

	AsteroidManager();

	void update();
	void spawn();
};
