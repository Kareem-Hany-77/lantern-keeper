#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include <math.h>
#include "menu.h"
#include "game.h"
#include "config.h"
#include "ui.h"
#include "text.h"
#include "shapes.h"
#include "progress.h"
#include "level_data.h"
#include "sound.h"
#include "decor.h"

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

// A small padlock for levels that are not open yet
static void DrawPadlock(float cx, float cy) {
	glColor3f(0.40f, 0.38f, 0.45f);
	glLineWidth(3.0f);
	glBegin(GL_LINE_STRIP);                                   // the shackle
	for (int i = 0; i <= 12; i++) {
		float a = 3.14159f * i / 12;
		glVertex2f(cx + cosf(a) * 8, cy + 6 + sinf(a) * 9);
	}
	glEnd();
	glLineWidth(1.0f);
	DrawRect(cx - 12, cy - 12, 24, 18);                       // the body
	glColor3f(0.16f, 0.15f, 0.20f);
	DrawRect(cx - 2, cy - 7, 4, 8);                           // keyhole
}

static void DrawLevelButton(int i) {
	const Button &b = levelButtons[i];
	float cx = b.x + b.w / 2, cy = b.y + b.h / 2, t = UiTime();
	bool sel = (i == levelSel);
	if (ProgressIsUnlocked(i + 1)) {
		if (sel) {
			float pulse = 0.85f + 0.15f * sinf(t * 4.0f);
			DrawGlow(cx, cy, b.w * 0.95f, b.h * 0.95f, 1.0f, 0.55f, 0.12f, 0.24f * pulse);
			const float top[4] = { 1.00f, 0.66f, 0.20f, 1.0f }, bot[4] = { 0.72f, 0.33f, 0.08f, 1.0f };
			DrawChamfered(b.x, b.y, b.w, b.h, 14, top, bot);
			DrawChamferedOutline(b.x, b.y, b.w, b.h, 14, 1.0f, 0.90f, 0.55f, 1.0f, 2.0f);
		} else {
			const float top[4] = { 0.20f, 0.20f, 0.29f, 0.94f }, bot[4] = { 0.09f, 0.09f, 0.14f, 0.94f };
			DrawChamfered(b.x, b.y, b.w, b.h, 14, top, bot);
			DrawChamferedOutline(b.x, b.y, b.w, b.h, 14, 0.62f, 0.50f, 0.34f, 0.8f, 1.5f);
		}
		if (sel) glColor3f(1.0f, 0.98f, 0.90f); else glColor3f(0.94f, 0.88f, 0.76f);
		DrawTextSizedMiddle(cx, b.y + b.h * 0.60f, b.label, 44, true, 0);          // the level number
		if (ProgressIsDone(i + 1)) {                                               // stars earned on this level
			for (int s = 0; s < 3; s++) {
				if (s < ProgressStars(i + 1)) glColor3f(1.0f, 0.82f, 0.20f);
				else if (sel)                 glColor3f(0.55f, 0.28f, 0.08f);       // empty star on the lit card
				else                          glColor3f(0.27f, 0.27f, 0.34f);
				DrawStar(cx + (s - 1) * 26.0f, b.y + 18, 9);
			}
		}
		return;
	}
	const float top[4] = { 0.10f, 0.10f, 0.14f, 0.92f }, bot[4] = { 0.06f, 0.06f, 0.09f, 0.92f };   // locked level
	DrawChamfered(b.x, b.y, b.w, b.h, 14, top, bot);
	DrawChamferedOutline(b.x, b.y, b.w, b.h, 14, sel ? 0.85f : 0.30f, sel ? 0.50f : 0.28f, sel ? 0.10f : 0.30f, 0.9f, sel ? 2.0f : 1.0f);
	DrawPadlock(cx, cy + 4);
}

void LevelSelectDraw() {
	float t = UiTime();
	DrawMenuAmbience(t);

	DrawTitleGlow(WORLD_W / 2, 440, "SELECT LEVEL", 44, 6, t);
	DrawDivider(WORLD_W / 2, 422, 180);
	for (int i = 0; i < LEVEL_COUNT; i++) DrawLevelButton(i);

	char buf[64];                                   // name of the highlighted level
	if (ProgressIsUnlocked(levelSel + 1)) sprintf(buf, "%d  -  %s", levelSel + 1, LEVEL_NAMES[levelSel]);
	else sprintf(buf, "Locked  -  finish level %d first", levelSel);
	glColor3f(0.96f, 0.90f, 0.78f);
	DrawTextSizedCentered(WORLD_W / 2, 108, buf, 26, true, 2);

	glColor3f(0.58f, 0.54f, 0.50f);
	DrawTextCentered(WORLD_W / 2, 52, "ARROWS + ENTER      or      mouse          |          ESC  =  back", GLUT_BITMAP_HELVETICA_12);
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
