#include "Arrow.h"
#include <math.h>

#define PI 3.14159265359

float getAngleFromDirection(Direction d) {
	switch (d) {
		case Direction::UP:
			return PI / 2;
		case Direction::DOWN:
			return - PI / 2;
		case Direction::LEFT:
			return 0;
		case Direction::RIGHT:
			return PI;
		default:
			break;
	}
}

Arrow::Arrow(Direction direction, bool shifting) {
	this->direction = direction;
	this->shifting = shifting;

	this->radius = 400;
	this->speed = 350 * 87.5 / 60000;

	if (!shifting)
		this->targetDirection = direction;
	else {
		switch (direction)
		{
		case Direction::UP:
			this->targetDirection = Direction::DOWN;
			break;
		case Direction::DOWN:
			this->targetDirection = Direction::UP;
			break;
		case Direction::LEFT:
			this->targetDirection = Direction::RIGHT;
			break;
		case Direction::RIGHT:
			this->targetDirection = Direction::LEFT;
			break;
		default:
			break;
		}
	}

	this->angle = getAngleFromDirection(direction);
}

float Arrow::getX() {
	return - radius * cos(angle);
}

float Arrow::getY() {
	return - radius * sin(angle);
}

void Arrow::update(float deltaTime) {
	radius += speed * deltaTime;

	if (shifting && !shifted) {
		// rotate shape
	}
}

void Arrow::draw(GraphicsManager &gameManager) {
	gameManager.drawArrow(getX(), getY(), angle, shifting);
}
