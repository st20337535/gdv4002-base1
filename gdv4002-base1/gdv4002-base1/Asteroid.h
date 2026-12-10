#pragma once

#include "ScreenObject.h"

// Constants

static const char ASTEROID_ID[] = "asteroid";
static const int ASTEROID_MAX = 50;

// Asteroid definition

class Asteroid : public ScreenObject {
private:
	float angularVelocity;
	
	void onUpdate(double tDelta) override;
public:
	Asteroid(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity, float angularVelocity);
};
