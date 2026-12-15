#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>

#include "config.h"
#include "game.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "glut32.lib")

void InitGraphics(int argc, char *argv[]);
void SetTransformations();
void OnDisplay();
void OnTimer(int value);

int main(int argc, char *argv[]) {
	InitGraphics(argc, argv);
	return 0;
}

void InitGraphics(int argc, char *argv[]) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(WINDOW_W, WINDOW_H);
	glutCreateWindow("Lantern Keeper");

	GameInit();

	glutIgnoreKeyRepeat(1);              // clean key down/up for movement
	glutDisplayFunc(OnDisplay);
	glutReshapeFunc(GameReshape);
	glutKeyboardFunc(GameKey);
	glutKeyboardUpFunc(GameKeyUp);
	glutSpecialFunc(GameSpecialKey);
	glutSpecialUpFunc(GameSpecialKeyUp);
	glutMouseFunc(GameMouseClick);
	glutPassiveMotionFunc(GameMouseMove);
	glutMotionFunc(GameMouseDrag);
	glutTimerFunc(FRAME_MS, OnTimer, 0);
	glutMainLoop();
}

void SetTransformations() {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, WORLD_W, 0, WORLD_H);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void OnTimer(int value) {
	GameUpdate();
	glutPostRedisplay();
	glutTimerFunc(FRAME_MS, OnTimer, 0);
}

void OnDisplay() {
	glClearColor(0.0f, 0.0f, 0.0f, 1);      // pure black outside the 16:9 area (if any)
	glClear(GL_COLOR_BUFFER_BIT);
	SetTransformations();

	GameDraw();

	glutSwapBuffers();
}
