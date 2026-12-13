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
#include "shapes.h"
#include "progress.h"
#include "level_data.h"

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
	else        { levelSel = ProgressHighestUnlocked() - 1; gState = STATE_LEVEL_SELECT; }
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
static void DrawLevelButton(int i) {
	const Button &b = levelButtons[i];
	if (ProgressIsUnlocked(i + 1)) {
		DrawButton(b, i == levelSel);
		if (ProgressIsDone(i + 1)) {
			glColor3f(0.40f, 0.95f, 0.50f);
			DrawText(b.x + 8, b.y + 8, "DONE", GLUT_BITMAP_HELVETICA_12);
		}
		return;
	}
	glColor3f(0.09f, 0.09f, 0.12f);                              // locked level
	DrawRect(b.x, b.y, b.w, b.h);
	glColor3f(0.35f, 0.35f, 0.42f);
	DrawTextCentered(b.x + b.w / 2, b.y + b.h / 2 - 5, "LOCKED", GLUT_BITMAP_HELVETICA_12);
	if (i == levelSel) {
		glColor3f(0.85f, 0.50f, 0.10f);
		glBegin(GL_LINE_LOOP);
			glVertex2f(b.x, b.y);  glVertex2f(b.x + b.w, b.y);
			glVertex2f(b.x + b.w, b.y + b.h);  glVertex2f(b.x, b.y + b.h);
		glEnd();
	}
}

void LevelSelectDraw() {
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 500, "SELECT LEVEL", GLUT_BITMAP_TIMES_ROMAN_24);

	for (int i = 0; i < LEVEL_COUNT; i++) DrawLevelButton(i);

	char buf[64];                                                // name of the highlighted level
	if (ProgressIsUnlocked(levelSel + 1)) sprintf(buf, "%d  -  %s", levelSel + 1, LEVEL_NAMES[levelSel]);
	else sprintf(buf, "Locked  -  finish level %d first", levelSel);
	glColor3f(0.90f, 0.90f, 0.90f);
	DrawTextCentered(WORLD_W / 2, 125, buf);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 60, "ARROWS + ENTER  or  mouse   |   ESC = back   |   U = unlock all (testing)");
}

static void StartSelected(int i) {
	if (ProgressIsUnlocked(i + 1)) StartGame(MODE_LEVELS, i + 1);
}

void LevelSelectKey(unsigned char key) {
	if (key == 13) StartSelected(levelSel);
	if (key == 27) GoToMenu();
	if (key == 'u' || key == 'U') ProgressUnlockAll();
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
		if (PointInButton(levelButtons[i], wx, wy)) StartSelected(i);
}
