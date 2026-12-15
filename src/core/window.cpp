#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>
#include "window.h"
#include "config.h"

static int  viewX = 0, viewY = 0, viewW = WINDOW_W, viewH = WINDOW_H;   // the 4:3 drawing area
static int  winW = WINDOW_W, winH = WINDOW_H;                           // window client size in pixels
static bool fullscreen = false;

void WindowOnReshape(int w, int h) {
	if (w < 1) w = 1;
	if (h < 1) h = 1;
	winW = w;  winH = h;
	float scale = (float)w / WORLD_W;
	if ((float)h / WORLD_H < scale) scale = (float)h / WORLD_H;   // fit inside, keep 4:3
	viewW = (int)(WORLD_W * scale);  viewH = (int)(WORLD_H * scale);
	viewX = (w - viewW) / 2;         viewY = (h - viewH) / 2;
	glViewport(viewX, viewY, viewW, viewH);
}

void WindowToWorld(int mx, int my, float &wx, float &wy) {
	wx = (mx - viewX) * WORLD_W / viewW;
	wy = WORLD_H - (my - viewY) * WORLD_H / viewH;
}

// The whole window except a strip at the bottom (stripWorld world units tall, measured from the
// bottom of the 4:3 picture). Pixels, origin top-left, like a Windows child window.
void WindowVideoArea(float stripWorld, int &px, int &py, int &pw, int &ph) {
	px = 0;  py = 0;
	pw = winW;
	ph = winH - viewY - (int)(stripWorld * viewH / WORLD_H);
	if (ph < 1) ph = 1;
}

int  WindowWidth()   { return winW; }
int  WindowHeight()  { return winH; }
bool WindowHasBars() { return viewX > 0 || viewY > 0; }

void WindowFullViewport() {
	glViewport(0, 0, winW, winH);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, winW, 0, winH);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void WindowGameViewport() {
	glViewport(viewX, viewY, viewW, viewH);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, WORLD_W, 0, WORLD_H);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void WindowSetFullscreen(bool on) {
	fullscreen = on;
	if (on) {
		glutFullScreen();
	} else {
		glutReshapeWindow(WINDOW_W, WINDOW_H);
		glutPositionWindow(100, 100);
	}
}

bool WindowIsFullscreen() { return fullscreen; }
