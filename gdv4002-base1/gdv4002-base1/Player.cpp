#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
	glm::vec2 initPosition,
	float initOrientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float initialPlayerSpeed
) : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {
	this->playerSpeed = initialPlayerSpeed;
}

void Player::update(double tDelta) {
	if (keys.test(Key::W)) {
		this->position.y += this->playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::S)) {
		this->position.y -= this->playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::A)) {
		this->position.x -= this->playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::D)) {
		this->position.x += this->playerSpeed * (float)tDelta;
	}
}