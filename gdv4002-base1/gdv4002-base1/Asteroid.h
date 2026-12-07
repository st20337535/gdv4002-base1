#pragma once

#include "ScreenObject.h"

// Global functions

void spawnAsteroid();

// Asteroid definition

class Asteroid : public ScreenObject {
private:
	float angularVelocity;
	
	void onUpdate(double tDelta) override;
public:
	Asteroid(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity, float angularVelocity, glm::ivec2 _hitSize);
};
