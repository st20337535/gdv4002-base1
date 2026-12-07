#include "Player.h"
#include "Engine.h"
#include "ScreenObject.h"
#include "Bullet.h"
#include "Keys.h"
#include <bitset>

// Global variables

static const float FIRE_RATE = 0.25f; // seconds

extern std::bitset<5> keys;

// Class implementation

Player::Player(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float mass,
	glm::ivec2 hitSize
) : ScreenObject(initPosition, initOrientation, initSize, initTextureID, hitSize) {
	this->mass = mass;
	this->fireCooldown = 0.0f;
}

void Player::onUpdate(double tDelta) {
	const float thrust = 2.0f;
	
	// handle bullet firing

	if (this->fireCooldown > 0.0f)
		this->fireCooldown -= (float)tDelta;

	if (keys.test(Key::SPACE))
		this->fireBullet();

	// accumulate forces

	float force = 0.0f;

	if (keys.test(Key::W)) {
		force += thrust;
	}
	if (keys.test(Key::S)) {
		force -= thrust;
	}
	if (keys.test(Key::A)) {
		this->orientation += 2.0f * (float)tDelta;
	}
	if (keys.test(Key::D)) {
		this->orientation -= 2.0f * (float)tDelta;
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

void Player::fireBullet() {
	if (this->fireCooldown > 0.0f) return;
	spawnBullet(this->position, this->orientation);
	this->fireCooldown = FIRE_RATE;
}

glm::vec2 Player::getVelocity() {
	return this->velocity;
}