#include <GL/glut.h>
#include "GraphicsManager.h"
#include <cstdio>

int logWidth = 100;
int logHeight = 100;
int phyHeight = 800;
int phyWidth = 800;
int centerX = logWidth / 2;
int centerY = logHeight / 2;

int FPS = 60; // Interval for the timer in milliseconds

void GraphicsManager::timerCallback(int) {
	updateFunc();

	glClear(GL_COLOR_BUFFER_BIT);
	drawFunc();
	glutSwapBuffers();

	// glutPostRedisplay();
	glutTimerFunc(1000 / FPS, timerCallback, 0);
}

void GraphicsManager::startTimer() {
	glutTimerFunc(0, timerCallback, 0);
	glutMainLoop();
}

void GraphicsManager::drawPlayer(float x, float y, float angle) {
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

void GraphicsManager::drawArrow(float x, float y, float angle, bool shifting) {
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

void GraphicsManager::drawAnimatedBackground(int background[2]) {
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

void GraphicsManager::drawBackground() {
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

void GraphicsManager::printSome(char *str, int x, int y)
{
	glRasterPos2d(x, y);
	for (int i = 0; i < strlen(str); i++)
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
	glFlush();
}

void GraphicsManager::drawStats(int score, int combo, long long time) {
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

void GraphicsManager::setUpdateFunc(std::function<void()> callback) {
	updateFunc = callback;
}

void GraphicsManager::setDrawFunc(std::function<void()> callback) {
	drawFunc = callback;
}

void GraphicsManager::init2D() {
	glutInit(nullptr, {});
	glutInitWindowSize(phyWidth, phyHeight);
	glutInitWindowPosition(10, 10);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
	glutCreateWindow("Project Rhombus");

	glClearColor(1.0f, 0.0f, 0.392f, 1.0f);
	glMatrixMode(GL_PROJECTION);
	gluOrtho2D(0.0, logWidth, 0.0, logHeight);
}
