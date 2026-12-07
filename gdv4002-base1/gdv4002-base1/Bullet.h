#pragma once

#include "ScreenObject.h"

// Global functions

void spawnBullet(glm::vec2 position, float orientation);

// Bullet definition

class Bullet : public ScreenObject {
private:
	void onUpdate(double tDelta) override;
	void onOffScreen(float wrapx, float wrapy) override;
public:
	Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity);
};
