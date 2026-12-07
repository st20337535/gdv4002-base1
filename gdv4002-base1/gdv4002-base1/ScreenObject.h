#pragma once

#include "GameObject2D.h"

class ScreenObject : public GameObject2D {
protected:
	glm::vec2 velocity;
	glm::ivec2 hitSize;
private:
	virtual void onUpdate(double tDelta) {}
	virtual void onOffScreen(float wrapx, float wrapy);
public:
	ScreenObject(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::ivec2 hitSize);

	void update(double tDelta) override;
	bool isColliding(glm::vec2 tarPos, glm::vec2 tarSize);
};
