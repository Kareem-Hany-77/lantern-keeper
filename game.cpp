#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>
#include <stdio.h>
#include "game.h"
#include "config.h"
#include "menu.h"
#include "text.h"

GameState gState = STATE_MENU;
GameMode  gMode  = MODE_SURVIVAL;
int       gLevel = 1;

static int winW = WINDOW_W, winH = WINDOW_H;

// window pixels -> world coordinates (y flipped)
static void ToWorld(int mx, int my, float &wx, float &wy) {
	wx = mx * WORLD_W / winW;
	wy = WORLD_H - my * WORLD_H / winH;
}

void GameInit() {
	MenuInit();
}

void StartGame(GameMode mode, int level) {
	gMode = mode;
	gLevel = level;
	gState = STATE_PLAYING;
}

void GoToMenu() {
	gState = STATE_MENU;
}

void GameUpdate() {
	switch (gState) {
		case STATE_PLAYING: /* later: player, enemies, light, oil */ break;
		default: break;
	}
}

static void DrawPlaceholderPlaying() {
	char buf[64];
	glColor3f(1, 1, 1);
	if (gMode == MODE_SURVIVAL) sprintf(buf, "SURVIVAL MODE");
	else                        sprintf(buf, "LEVEL %d / %d", gLevel, LEVEL_COUNT);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 + 20, buf, GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.6f, 0.6f, 0.6f);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 - 20, "(game goes here)  -  ESC to go back");
}

void GameDraw() {
	switch (gState) {
		case STATE_MENU:         MenuDraw();        break;
		case STATE_LEVEL_SELECT: LevelSelectDraw(); break;
		case STATE_PLAYING:      DrawPlaceholderPlaying(); break;
	}
}

void GameKey(unsigned char key, int x, int y) {
	switch (gState) {
		case STATE_MENU:         MenuKey(key);        break;
		case STATE_LEVEL_SELECT: LevelSelectKey(key); break;
		case STATE_PLAYING:      if (key == 27) GoToMenu(); break;
	}
}

void GameSpecialKey(int key, int x, int y) {
	switch (gState) {
		case STATE_MENU:         MenuSpecialKey(key);        break;
		case STATE_LEVEL_SELECT: LevelSelectSpecialKey(key); break;
		default: break;
	}
}

void GameMouseMove(int x, int y) {
	float wx, wy; ToWorld(x, y, wx, wy);
	if (gState == STATE_MENU)         MenuMouseMove(wx, wy);
	if (gState == STATE_LEVEL_SELECT) LevelSelectMouseMove(wx, wy);
}

void GameMouseClick(int button, int state, int x, int y) {
	if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
	float wx, wy; ToWorld(x, y, wx, wy);
	if (gState == STATE_MENU)         MenuMouseClick(wx, wy);
	if (gState == STATE_LEVEL_SELECT) LevelSelectMouseClick(wx, wy);
}

void GameReshape(int w, int h) {
	winW = w; winH = h;
	glViewport(0, 0, w, h);
}
