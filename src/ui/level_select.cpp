#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "menu.h"
#include "game.h"
#include "config.h"
#include "ui.h"
#include "text.h"
#include "shapes.h"
#include "progress.h"
#include "level_data.h"
#include "sound.h"

static Button levelButtons[LEVEL_COUNT];
static char   levelLabels[LEVEL_COUNT][4];
static int    levelSel = 0;
static const int COLS = 5;

void LevelSelectInit() {
	const float startX = (WORLD_W - 648.0f) / 2.0f;
	for (int i = 0; i < LEVEL_COUNT; i++) {
		sprintf(levelLabels[i], "%d", i + 1);
		levelButtons[i].label = levelLabels[i];
		levelButtons[i].w = 104; levelButtons[i].h = 96;
		levelButtons[i].x = startX + (i % COLS) * 136;
		levelButtons[i].y = 300 - (i / COLS) * 124;
	}
}

void LevelSelectOpen() {
	levelSel = ProgressHighestUnlocked() - 1;       // start on the furthest level
	gState = STATE_LEVEL_SELECT;
}

static void DrawLevelButton(int i) {
	const Button &b = levelButtons[i];
	if (ProgressIsUnlocked(i + 1)) {
		DrawButton(b, i == levelSel);
		if (ProgressIsDone(i + 1)) {                // stars earned on this level
			for (int s = 0; s < 3; s++) {
				if (s < ProgressStars(i + 1)) glColor3f(1.0f, 0.82f, 0.20f); else glColor3f(0.25f, 0.25f, 0.30f);
				DrawStar(b.x + b.w / 2 + (s - 1) * 26.0f, b.y + 17, 9);
			}
		}
		return;
	}
	glColor3f(0.09f, 0.09f, 0.12f);                 // locked level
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
	DrawTextCentered(WORLD_W / 2, 465, "SELECT LEVEL", GLUT_BITMAP_TIMES_ROMAN_24);
	for (int i = 0; i < LEVEL_COUNT; i++) DrawLevelButton(i);

	char buf[64];                                   // name of the highlighted level
	if (ProgressIsUnlocked(levelSel + 1)) sprintf(buf, "%d  -  %s", levelSel + 1, LEVEL_NAMES[levelSel]);
	else sprintf(buf, "Locked  -  finish level %d first", levelSel);
	glColor3f(0.90f, 0.90f, 0.90f);
	DrawTextCentered(WORLD_W / 2, 112, buf);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 50, "ARROWS + ENTER  or  mouse   |   ESC = back   |   U = unlock all (testing)");
}

static void StartSelected(int i) {
	if (!ProgressIsUnlocked(i + 1)) return;
	SoundPlay(SFX_CLICK);
	StartGame(MODE_LEVELS, i + 1);
}

void LevelSelectKey(unsigned char key) {
	if (key == 13) StartSelected(levelSel);
	if (key == 27) GoToMenu();
	if (key == 'u' || key == 'U') ProgressUnlockAll();
}

void LevelSelectSpecialKey(int key) {
	int before = levelSel;
	if (key == GLUT_KEY_RIGHT && levelSel % COLS < COLS - 1) levelSel++;
	if (key == GLUT_KEY_LEFT  && levelSel % COLS > 0)        levelSel--;
	if (key == GLUT_KEY_DOWN  && levelSel + COLS < LEVEL_COUNT) levelSel += COLS;
	if (key == GLUT_KEY_UP    && levelSel - COLS >= 0)          levelSel -= COLS;
	if (levelSel != before) SoundPlay(SFX_CLICK);
}

void LevelSelectMouseMove(float wx, float wy) {
	for (int i = 0; i < LEVEL_COUNT; i++)
		if (PointInButton(levelButtons[i], wx, wy)) levelSel = i;
}

void LevelSelectMouseClick(float wx, float wy) {
	for (int i = 0; i < LEVEL_COUNT; i++)
		if (PointInButton(levelButtons[i], wx, wy)) StartSelected(i);
}
