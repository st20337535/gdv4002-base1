#pragma once

#include "ScreenObject.h"

class Player : public ScreenObject {
private:
    void onUpdate(double tDelta) override;
public:
    Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initMass);

    glm::vec2 getVelocity();
};