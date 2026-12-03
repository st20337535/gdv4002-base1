#include "Player.h"
#include "Engine.h"
#include "ScreenObject.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float initMass
) : ScreenObject(initPosition, initOrientation, initSize, initTextureID, initMass) {}

void Player::onUpdate(double tDelta) {
	const float thrust = 2.0f;
	
	float force = 0.0f;

	// accumulate forces

	if (keys.test(Key::W)) {
		force += thrust;
	}
	if (keys.test(Key::S)) {
		force -= thrust;
	}
	if (keys.test(Key::A)) {
		this->orientation += 1.0f * (float)tDelta;
	}
	if (keys.test(Key::D)) {
		this->orientation -= 1.0f * (float)tDelta;
	}

	// interpolate velocity to zero so the ship stops moving when no key is pressed
	// TODO: calculate deceleration based on mass?
	this->velocity += (glm::vec2(0.0f, 0.0f) - this->velocity) * (float)tDelta;

	// movement vector can be represented as a triangle where the hypotenuse is the magnitude
	// given the hypotenuse (magnitude), we can find the length of the adjacent (x) and opposite (y) at a given angle
	// theta = acos a/h = asin o/h

	// calculate acceleration (magnitude of movement vector)
	float v = force * (1.0f / this->mass); // hypotenuse

	// integrate to get new velocity
	float x = cosf(this->orientation) * v; // adjacent
	float y = sinf(this->orientation) * v; // opposite
	this->velocity += glm::vec2(x, y) * (float)tDelta;
	//printf("%f (%f,%f) (%f,%f) %f\n", v, x, y, this->position.x, this->position.y, this->orientation);
}

glm::vec2 Player::getVelocity() {
	return this->velocity;
}