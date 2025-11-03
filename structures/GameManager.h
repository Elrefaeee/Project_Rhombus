#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "Player.h"
#include "Arrow.h"
#include <vector>

class GameManager {
public:
	Player player;

	std::vector<Arrow> arrows;

	std::vector<int[2]> backgrounds;

	int score;
	int combo;
	bool running;
	float startTime;
	float lastDisplayTime;
	float nextBeatTime;

	char* songPath;
	float bpm;

	GameManager(Player &player);

	void update();
	void draw(GraphicsManager &graphicsManager);
	void onbeat();
	void onKeyboard(unsigned char key, int x, int y);
	void onSpecialKeyboard(int key, int x, int y);
	void start(GraphicsManager &graphicsManager);
};

#endif