#ifndef PLAYER_H
#define PLAYER_H

#include "Direction.h"
#include "GraphicsManager.h"

class Player {
public:
	float x, y;

	Direction direction;

	Player(int x, int y);
	void draw(GraphicsManager &graphicsManager);
	void update(float deltaTime);
};

#endif