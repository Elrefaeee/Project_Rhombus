#include "Player.h"

#define PI 3.14159265359

Player::Player(int x, int y) {
	this->x = x;
	this->y = y;

	this->direction = Direction::UP;
}

void Player::update(float deltaTime) {

}

void Player::draw(GraphicsManager &graphicsManager) {
	float angle;

	switch (direction)
	{
	case Direction::UP:
		angle = PI / 2;
		break;
	case Direction::DOWN:
		angle = - PI / 2;
		break;
	case Direction::LEFT:
		angle = 0;
		break;
	case Direction::RIGHT:
		angle = PI;
		break;
	default:
		break;
	}

	graphicsManager.drawPlayer(x, y, angle);
}
