#pragma once

#include "GameObject2D.h"

class ScreenObject : public GameObject2D {
protected:
	glm::vec2 velocity;

	virtual void onUpdate(double tDelta);
public:
	ScreenObject(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID);

	void update(double tDelta) override;
};
