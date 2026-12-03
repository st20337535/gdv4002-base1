#pragma once

#include "GameObject2D.h"

class ScreenObject : public GameObject2D {
protected:
	float mass;
	glm::vec2 velocity;

	virtual void onUpdate(double tDelta);
public:
	ScreenObject(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass);

	void update(double tDelta) override;
};
