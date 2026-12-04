#include "Player.h"
#include "Engine.h"
#include "ScreenObject.h"
#include "Bullet.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float mass
) : ScreenObject(initPosition, initOrientation, initSize, initTextureID) {
	this->mass = mass;
}

void Player::onUpdate(double tDelta) {
	const float thrust = 2.0f;
	
	// fire bullets

	if (keys.test(Key::SPACE)) {
		spawnBullet(this->position, this->orientation);
	}

	// accumulate forces

	float force = 0.0f;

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
	// simplified form of v + ((0,0) - v) * dt
	this->velocity -= this->velocity * (float)tDelta;

	// movement vector can be represented as a triangle where the hypotenuse is the magnitude
	// given the hypotenuse (magnitude), we can find the length of the adjacent (x) and opposite (y) at a given angle
	// theta = acos a/h = asin o/h

	// calculate acceleration (magnitude of movement vector)
	float length = force * (1.0f / this->mass); // hypotenuse

	// integrate to get new velocity
	float x = cosf(this->orientation) * length; // adjacent
	float y = sinf(this->orientation) * length; // opposite
	this->velocity += glm::vec2(x, y) * (float)tDelta;
}

glm::vec2 Player::getVelocity() {
	return this->velocity;
}