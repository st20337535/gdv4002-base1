#pragma once

#include "ScreenObject.h"

class Player : public ScreenObject {
private:
    float mass;
    float fireCooldown;
    
    void onUpdate(double tDelta) override;
public:
    Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass, glm::ivec2 hitSize);

    void fireBullet();
    glm::vec2 getVelocity();
};