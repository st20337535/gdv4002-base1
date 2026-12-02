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
	
	glm::vec2 F = glm::vec2(0.0f, 0.0f);

	// accumulate forces
	if (keys.test(Key::W)) {
		F += glm::vec2(0.0f, thrust);
	}
	if (keys.test(Key::S)) {
		F += glm::vec2(0.0f, -thrust);
	}
	if (keys.test(Key::A)) {
		F += glm::vec2(-thrust, 0.0f);
	}
	if (keys.test(Key::D)) {
		F += glm::vec2(thrust, 0.0f);
	}

	// calculate acceleration
	glm::vec2 a = F * (1.0f / this->mass);

	// integrate to get new velocity
	this->velocity += a * (float)tDelta;

	// integrate to get new position
	this->position += this->velocity * (float)tDelta;
}