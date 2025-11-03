#include "GameManager.h"
#include <chrono>
#include <windows.h>
#include <mmsystem.h>
#include <random>

long long getCurrentTime() {
	auto now = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
	long long milliseconds = duration.count();

	return milliseconds;
}

GameManager::GameManager(Player &player) :
	player(player),
	score(0),
	combo(0),
	running(false),
	startTime(0.0f),
	lastDisplayTime(0.0f),
	songPath("audio lowered.wav"),
	bpm(0.0f)
{
	arrows.reserve(20);
	backgrounds.reserve(10);
};

void GameManager::update() {
	if (!running)
		return;

	// check if song has ended -> set running to false && return
	long long currentTime = getCurrentTime();
	float deltaTime = lastDisplayTime - currentTime;

	if (currentTime > nextBeatTime) {
		onbeat();
		nextBeatTime += 60000 / bpm;
	}

	auto bg = backgrounds.begin();
	while (bg != backgrounds.end()) {
		(*bg)[1] += 0.09;
		if ((*bg)[1] > 110)
			bg = backgrounds.erase(bg);
	}

	player.update(deltaTime);

	auto arrow = arrows.begin();
	while (arrow != arrows.end()) {
		arrow->update(deltaTime);
		if (arrow->radius < 20.0f) {
			if (player.direction == arrow->direction) { // successful arrow hit
				score++;
				combo++;
				arrow = arrows.erase(arrow);
			} else { // unsuccessful arrow hit
				combo = 0;
				arrow++;
			}
		}
	}

	lastDisplayTime = currentTime;
};

void GameManager::draw(GraphicsManager &graphicsManager) {
	auto bg = backgrounds.begin();
	while (bg != backgrounds.end()) {
		graphicsManager.drawAnimatedBackground(*bg);
	}

	graphicsManager.drawBackground();

	auto arrow = arrows.begin();
	while (arrow != arrows.end()) {
		arrow->draw(graphicsManager);
	}

	player.draw(graphicsManager);

	graphicsManager.drawStats(score, combo, getCurrentTime() - startTime);
}

void GameManager::onbeat() {
	if (!running)
		return;

	std::random_device rd;
	std::uniform_int_distribution<int> directionDist(0, 3);
	int randomIndex = directionDist(rd);

	std::uniform_int_distribution<int> shiftingDist(0, 99);
	int randomNumber = shiftingDist(rd);

	Direction randomDirection = static_cast<Direction>(randomIndex);
	Arrow newArrow(randomDirection, randomNumber < 20);
	arrows.push_back(newArrow);

	int bg[2] = { randomNumber % 3, 0 };
	backgrounds.push_back(bg);
}

void GameManager::onKeyboard(unsigned char key, int x, int y) {
	// closing game key
	if (key == 27)
	{ // escape
		exit(0);
	}
	// if(key == 13){ //enter
	//	Time::stopwatch();
	//	glutSpecialFunc(specialKeyboard);
	// }
}

void GameManager::onSpecialKeyboard(int key, int x, int y)
{
	if (key == 0x0065)
		player.direction = Direction::UP;
	else if (key == 0x0067)
		player.direction = Direction::DOWN;
	else if (key == 0x0064)
		player.direction = Direction::LEFT;
	else if (key == 0x0066)
		player.direction = Direction::RIGHT;
}

void GameManager::start(GraphicsManager &graphicsManager) {
	startTime = getCurrentTime();
	nextBeatTime = startTime + 60;
	running = true;

	sndPlaySound("audio lowered.wav", SND_ASYNC);

	graphicsManager.startTimer();
}
