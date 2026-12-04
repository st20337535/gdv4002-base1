#pragma once

#include "ScreenObject.h"

class Player : public ScreenObject {
private:
    float mass;
    
    void onUpdate(double tDelta) override;
public:
    Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass);

    glm::vec2 getVelocity();
};