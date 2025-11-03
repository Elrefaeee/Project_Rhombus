#ifndef ARROW_H
#define ARROW_H

#include "GraphicsManager.h"
#include "Direction.h"

class Arrow {
public:
	float radius;
	float angle;
	float speed;
	bool shifting; // false: normal arrow	true: blue arrow
	bool shifted; // state represents if arrow already shifted

	Direction direction;
	Direction targetDirection;

	Arrow(Direction direction, bool shifting);

	float getX();
	float getY();

	void update(float deltaTime);
	void draw(GraphicsManager &gameManager);
};

#endif