#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "game.h"
#include "config.h"
#include "ui.h"
#include "text.h"

// ---------- main menu ----------
static Button menuButtons[2];
static int menuSel = 0;

// ---------- level select ----------
static Button levelButtons[LEVEL_COUNT];
static char   levelLabels[LEVEL_COUNT][4];
static int    levelSel = 0;
static const int COLS = 5;

void MenuInit() {
	menuButtons[0].label = "SURVIVAL";
	menuButtons[1].label = "LEVELS";
	for (int i = 0; i < 2; i++) {
		menuButtons[i].w = 260; menuButtons[i].h = 60;
		menuButtons[i].x = WORLD_W / 2 - 130;
		menuButtons[i].y = 300 - i * 90;
	}

	for (int i = 0; i < LEVEL_COUNT; i++) {
		sprintf(levelLabels[i], "%d", i + 1);
		levelButtons[i].label = levelLabels[i];
		levelButtons[i].w = 100; levelButtons[i].h = 100;
		levelButtons[i].x = 70 + (i % COLS) * 130;
		levelButtons[i].y = 300 - (i / COLS) * 130;
	}
}

// ================= MAIN MENU =================
static void MenuActivate(int i) {
	if (i == 0) StartGame(MODE_SURVIVAL, 0);
	else        { levelSel = 0; gState = STATE_LEVEL_SELECT; }
}

void MenuDraw() {
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 480, "LANTERN KEEPER", GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.6f, 0.6f, 0.65f);
	DrawTextCentered(WORLD_W / 2, 440, "Platformer where light is your health");

	for (int i = 0; i < 2; i++) DrawButton(menuButtons[i], i == menuSel);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 60, "UP/DOWN + ENTER  or  mouse");
}

void MenuKey(unsigned char key) {
	if (key == 13) MenuActivate(menuSel);          // ENTER
	if (key == 27) exit(0);                        // ESC
}

void MenuSpecialKey(int key) {
	if (key == GLUT_KEY_UP)   menuSel = (menuSel + 1) % 2;
	if (key == GLUT_KEY_DOWN) menuSel = (menuSel + 1) % 2;
}

void MenuMouseMove(float wx, float wy) {
	for (int i = 0; i < 2; i++)
		if (PointInButton(menuButtons[i], wx, wy)) menuSel = i;
}

void MenuMouseClick(float wx, float wy) {
	for (int i = 0; i < 2; i++)
		if (PointInButton(menuButtons[i], wx, wy)) MenuActivate(i);
}

// ================= LEVEL SELECT =================
void LevelSelectDraw() {
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 500, "SELECT LEVEL", GLUT_BITMAP_TIMES_ROMAN_24);

	for (int i = 0; i < LEVEL_COUNT; i++) DrawButton(levelButtons[i], i == levelSel);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 60, "ARROWS + ENTER  or  mouse   |   ESC = back");
}

void LevelSelectKey(unsigned char key) {
	if (key == 13) StartGame(MODE_LEVELS, levelSel + 1);
	if (key == 27) GoToMenu();
}

void LevelSelectSpecialKey(int key) {
	if (key == GLUT_KEY_RIGHT && levelSel % COLS < COLS - 1) levelSel++;
	if (key == GLUT_KEY_LEFT  && levelSel % COLS > 0)        levelSel--;
	if (key == GLUT_KEY_DOWN  && levelSel + COLS < LEVEL_COUNT) levelSel += COLS;
	if (key == GLUT_KEY_UP    && levelSel - COLS >= 0)          levelSel -= COLS;
}

void LevelSelectMouseMove(float wx, float wy) {
	for (int i = 0; i < LEVEL_COUNT; i++)
		if (PointInButton(levelButtons[i], wx, wy)) levelSel = i;
}

void LevelSelectMouseClick(float wx, float wy) {
	for (int i = 0; i < LEVEL_COUNT; i++)
		if (PointInButton(levelButtons[i], wx, wy)) StartGame(MODE_LEVELS, i + 1);
}
