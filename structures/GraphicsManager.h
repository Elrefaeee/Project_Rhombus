#ifndef GRAPHICS_MANAGER_H
#define GRAPHICS_MANAGER_H

#include <functional>

class GraphicsManager {
public:
	static int centerX;
	static int centerY;

	static void init2D();

	static std::function<void()> updateFunc;
	static void setUpdateFunc(std::function<void()> callback);

	static std::function<void()> drawFunc;
	static void setDrawFunc(std::function<void()> callback);

	static void timerCallback(int);
	static void startTimer();
	static void printSome(char *str, int x, int y);

	static void drawAnimatedBackground(int background[2]);
	static void drawBackground();
	static void drawStats(int score, int combo, long long time);
	static void drawPlayer(float x, float y, float angle);
	static void drawArrow(float x, float y, float angle, bool shifting);
};

#endif