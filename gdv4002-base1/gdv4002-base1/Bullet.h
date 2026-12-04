#pragma once

#include "GameObject2D.h"

// Global functions

void spawnBullet(glm::vec2 position, float orientation);
void cullBullets();

// Bullet definition

class Bullet : public GameObject2D {
private:
	glm::vec2 velocity;
	bool canDelete;
public:
	Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity);
	
	void update(double tDelta);
	bool shouldCull();
};
