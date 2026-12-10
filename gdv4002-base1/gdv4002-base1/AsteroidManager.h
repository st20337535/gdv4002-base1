#pragma once

#include "Asteroid.h"
#include <random>

static const int ASTEROIDS_MAX = 100;

class AsteroidManager {
private:
	Asteroid* asteroids[ASTEROIDS_MAX] = {};
	GLuint asteroidTexture = 0;

	std::mt19937 rng;

	int getNextIndex();
public:
	static AsteroidManager* instance;

	AsteroidManager();

	void update();
	void spawn();
};
