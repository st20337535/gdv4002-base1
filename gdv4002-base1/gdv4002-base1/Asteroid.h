#pragma once

#include "ScreenObject.h"

// Global functions

void spawnAsteroid();

// Asteroid class

class Asteroid : public ScreenObject {
private:
	float angularVelocity;
	
	void onUpdate(double tDelta) override;
public:
	Asteroid(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initMass, glm::vec2 initVelocity, float angularVelocity);
	
};
