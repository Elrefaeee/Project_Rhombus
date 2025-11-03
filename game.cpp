/*Made by Youssef Tarek 20100326
  Made by Seif Ahmed Mansour 20102592
*/
#include <math.h>
#include <GL/glut.h>
#include <cstdio>
#include <vector>
#include <chrono>
#include <windows.h>
#include <mmsystem.h>
#include <random>

#define PI 3.14159265359

int logWidth = 100;
int logHeight = 100;
int phyHeight = 800;
int phyWidth = 800;
int centerX = logWidth / 2;
int centerY = logHeight / 2;
int FPS = 60;

enum class Direction { UP, DOWN, LEFT, RIGHT };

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

long long getCurrentTime() {
	auto now = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
	long long milliseconds = duration.count();

	return milliseconds;
}

class Player {
public:
	float x, y;

	Direction direction;

	Player(int x, int y) {
		this->x = x;
		this->y = y;

		this->direction = Direction::UP;
	}

	void update(float deltaTime) { }

	void draw(GraphicsManager &graphicsManager) {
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
};

class Arrow {
public:
	float radius;
	float angle;
	float speed;
	bool shifting; // false: normal arrow	true: blue arrow
	bool shifted; // state represents if arrow already shifted

	Direction direction;
	Direction targetDirection;

	Arrow(Direction direction, bool shifting) {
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


	float getX() {
		return - radius * cos(angle);
	}

	float getY() {
		return - radius * sin(angle);
	}

	void update(float deltaTime) {
		radius += speed * deltaTime;

		if (shifting && !shifted) {
			// rotate shape
		}
	}

	void draw(GraphicsManager &gameManager) {
		gameManager.drawArrow(getX(), getY(), angle, shifting);
	}
};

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

	GameManager(Player &player) :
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

	void update() {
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

	void draw(GraphicsManager &graphicsManager) {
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

	void onbeat() {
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

	void onKeyboard(unsigned char key, int x, int y) {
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

	void onSpecialKeyboard(int key, int x, int y)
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

	void start(GraphicsManager &graphicsManager) {
		startTime = getCurrentTime();
		nextBeatTime = startTime + 60;
		running = true;

		sndPlaySound("audio lowered.wav", SND_ASYNC);

		graphicsManager.startTimer();
	}
};

class GraphicsManager {
public:
	static void init2D();

	static std::function<void()> updateFunc;
	static void setUpdateFunc(std::function<void()> callback);

	static std::function<void()> drawFunc;
	static void setDrawFunc(std::function<void()> callback);

	void timerCallback(int) {
		updateFunc();

		glClear(GL_COLOR_BUFFER_BIT);
		drawFunc();
		glutSwapBuffers();

		// glutPostRedisplay();
		glutTimerFunc(1000 / FPS, timerCallback, 0);
	}

	void startTimer() {
		glutTimerFunc(0, timerCallback, 0);
		glutMainLoop();
	}

	void drawPlayer(float x, float y, float angle) {
		glPushMatrix();
		glTranslatef(x + centerX, y + centerX, 0.0f);
		glRotatef(angle, 0.0f, 0.0f, 1.0f);

		glColor3f(1.0f, 1.0f, 1.0f);

		glBegin(GL_POLYGON);

		glVertex2f(2, 2);
		glVertex2f(0, 3);
		glVertex2f(-3, 0);
		glVertex2f(0, -3);
		glVertex2f(2, -2);

		glEnd();

		glPopMatrix();
	}

	void drawArrow(float x, float y, float angle, bool shifting) {
		glPushMatrix();
		glTranslatef(x + centerX, y + centerX, 0.0f);
		glRotatef(angle, 0.0f, 0.0f, 1.0f);

		if (shifting)
			glColor3f(0.01f, 0.70f, 0.79f);
		else
			glColor3f(0.97f, 0.85f, 0.29f);

		glBegin(GL_POLYGON);

		glVertex2f(1, 1);
		glVertex2f(0, 2);
		glVertex2f(-2, 0);
		glVertex2f(0, -2);
		glVertex2f(1, -1);

		glEnd();

		glPopMatrix();
	}

	void drawAnimatedBackground(int background[2]) {
		glPushMatrix();
		glTranslatef(centerX, centerY, 0.0f);

		glScalef(background[1], background[1], 1.0f);

		switch(background[0]) {
			case 0:
				glColor3f(0.0f, 0.706f, 0.588f);
				break;
			case 1:
				glColor3f(0.906f, 0.816f, 0.039f);
				break;
			case 2:
				glColor3f(0.0f, 1.0f, 1.0f);
				break;
		}

		glBegin(GL_POLYGON);
		glVertex2f(0, 10);
		glVertex2f(10, 0);
		glVertex2f(0, -10);
		glVertex2f(-10, 0);
		glEnd();

		glPopMatrix();
	}

	void drawBackground() {
		// Large Rhombus
		glPushMatrix();
		glTranslatef(centerX, centerY, 0.0f);

		glColor3f(0.133f, 0.129f, 0.2f);

		glBegin(GL_POLYGON);
		glVertex2f(0, 40);
		glVertex2f(40, 40);
		glVertex2f(0, -40);
		glVertex2f(-40, 0);
		glEnd();

		// Outer Rhombus
		glColor3f(1.0f, 1.0f, 1.0f);

		glBegin(GL_POLYGON);
		glVertex2f(0, 10);
		glVertex2f(10, 0);
		glVertex2f(0, -10);
		glVertex2f(-10, 0);
		glEnd();

		// Inner Rhombus
		glColor3f(0.133f, 0.129f, 0.2f);

		glBegin(GL_POLYGON);
		glVertex2f(0, 6);
		glVertex2f(6, 0);
		glVertex2f(0, -6);
		glVertex2f(-6, 0);
		glEnd();

		// Lines
		glColor3f(1.0f, 1.0f, 1.0f);

		glBegin(GL_LINES);
		glVertex2f(7, 7);
		glVertex2f(18, 18);
		glEnd();

		glBegin(GL_LINES);
		glVertex2f(-7, 7);
		glVertex2f(-18, 18);
		glEnd();

		glBegin(GL_LINES);
		glVertex2f(7, 7);
		glVertex2f(18, 18);
		glEnd();

		glBegin(GL_LINES);
		glVertex2f(-7, -7);
		glVertex2f(-18, -18);
		glEnd();

		glPopMatrix();
	}

	void printSome(char *str, int x, int y)
	{
		glRasterPos2d(x, y);
		for (int i = 0; i < strlen(str); i++)
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
		glFlush();
	}

	void drawStats(int score, int combo, long long time) {
		char scoreString[50];
		char comboString[50];
		char timeString[50];
		// interaction
		int milliseconds = time % 1000;
		int seconds = time / 1000;

		sprintf(timeString, "%02d.%03d", seconds, milliseconds);
		sprintf(scoreString, "Score: %d", score);
		sprintf(comboString, "Combo: %d", combo);

		glColor3f(1.0f, 1.0f, 1.0f);
		printSome(timeString, centerX - 3.5, centerY + 25);
		printSome(scoreString, centerX - 3.5, centerY - 25);
		printSome(scoreString, centerX - 3.5, centerY);
	}

	void setUpdateFunc(std::function<void()> callback) {
		updateFunc = callback;
	}

	void setDrawFunc(std::function<void()> callback) {
		drawFunc = callback;
	}

	void init2D() {
		glutInit(nullptr, {});
		glutInitWindowSize(phyWidth, phyHeight);
		glutInitWindowPosition(10, 10);
		glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
		glutCreateWindow("Project Rhombus");

		glClearColor(1.0f, 0.0f, 0.392f, 1.0f);
		glMatrixMode(GL_PROJECTION);
		gluOrtho2D(0.0, logWidth, 0.0, logHeight);
	}

};

int main(int argc, char **argv)
{
	Player player(0, 0);
	GraphicsManager graphicsManager;
	GameManager gameManager(player);
	graphicsManager.init2D();
	gameManager.start(graphicsManager);

	return 0;
}
