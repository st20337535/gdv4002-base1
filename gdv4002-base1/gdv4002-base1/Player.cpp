#include "Engine.h"
#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float mass
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->mass = mass;
	this->velocity = glm::vec2(0.0f, 0.0f);
}

void Player::update(double tDelta) {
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

	// movement vector can be represented as a triangle where the hypotenuse is the magnitude
	// given the hypotenuse (magnitude), we can find the length of the adjacent (x) and opposite (y) at a given angle
	// theta = acos a/h = asin o/h

	// calculate acceleration (magnitude of movement vector)
	float v = force * (1.0f / this->mass); // hypotenuse

	// integrate to get new velocity
	float x = cosf(this->orientation) * v; // adjacent
	float y = sinf(this->orientation) * v; // opposite
	this->velocity += glm::vec2(x, y) * (float)tDelta;
	printf("%f (%f,%f) (%f,%f)\n", v, x, y, this->position.x, this->position.y);

	// integrate to get new position
	this->position += this->velocity * (float)tDelta;

	// interpolate velocity to zero
	// TODO: calculate deceleration based on mass?
	this->velocity += (glm::vec2(0.0f, 0.0f) - this->velocity) * (float)tDelta;

	// wrap the player's position on screen

	float planeWidth = getViewplaneWidth() * 1.2f;
	float planeHeight = getViewplaneHeight() * 1.2f;

	float xBound = planeWidth / 2.0f;
	float yBound = planeHeight / 2.0f;

	if (this->position.x <= -xBound)
		this->position.x += planeWidth;
	else if (this->position.x >= xBound)
		this->position.x -= planeWidth;

	if (this->position.y <= -yBound)
		this->position.y += planeHeight;
	else if (this->position.y >= yBound)
		this->position.y -= planeHeight;
}