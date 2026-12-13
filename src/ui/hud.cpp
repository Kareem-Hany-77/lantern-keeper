#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "hud.h"
#include "config.h"
#include "oil.h"
#include "shapes.h"
#include "ui.h"
#include "text.h"

static int tipFrames = 0;                  // how long this run has been going
static int blinkTick = 0;
static const int TIP_SHOW = 600;           // controls tip stays 10 seconds...
static const int TIP_FADE = 120;           // ...then fades out over 2 seconds

void HudReset()  { tipFrames = 0; }
void HudUpdate() { tipFrames++; }

static void OilBar() {
	const float x = WORLD_W - 250, y = WORLD_H - 40, w = 200, h = 16;
	float lvl = OilLevel();
	glColor3f(0.85f, 0.85f, 0.85f);
	DrawText(x - 48, y + 1, "OIL");
	glColor3f(0.20f, 0.20f, 0.27f);
	DrawRect(x - 2, y - 2, w + 4, h + 4);

	bool flash = lvl < 0.25f && (blinkTick / 10) % 2 == 0;
	if (flash)           glColor3f(1.00f, 0.20f, 0.20f);
	else if (lvl < 0.5f) glColor3f(0.95f, 0.75f, 0.15f);
	else                 glColor3f(0.95f, 0.55f, 0.10f);
	DrawRect(x, y, w * lvl, h);
	DrawRectA(x, y + h / 2, w * lvl, h / 2, 1, 1, 1, 0.18f);      // soft highlight

	char buf[8];
	sprintf(buf, "%d%%", (int)(lvl * 100 + 0.5f));
	glColor3f(0.90f, 0.90f, 0.90f);
	DrawText(x + w + 10, y + 1, buf, GLUT_BITMAP_HELVETICA_12);
}

static void Fade(float a, const char *text, float x, float y) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0.85f, 0.85f, 0.92f, a);
	DrawText(x, y, text, GLUT_BITMAP_HELVETICA_12);
	glDisable(GL_BLEND);
}

static void ControlsTip() {
	struct Item { const char *key; const char *what; };
	static const Item items[4] = { {"ARROWS / A D", "MOVE"}, {"SPACE", "JUMP"}, {"R", "RESTART"}, {"P", "PAUSE"} };
	void *f = GLUT_BITMAP_HELVETICA_12;

	if (tipFrames >= TIP_SHOW + TIP_FADE) {            // afterwards just a small reminder
		float w = DrawKeycap(15, 14, "P", 0.55f);
		Fade(0.55f, "PAUSE", 15 + w + 8, 21);
		return;
	}
	float a = (tipFrames < TIP_SHOW) ? 1.0f : (TIP_SHOW + TIP_FADE - tipFrames) / (float)TIP_FADE;
	float total = -26;
	for (int i = 0; i < 4; i++) total += TextWidth(items[i].key, f) + 16 + 8 + TextWidth(items[i].what, f) + 26;

	float x = (WORLD_W - total) / 2, y = 16;
	DrawRectA(x - 18, y - 9, total + 36, 40, 0, 0, 0, 0.55f * a);
	for (int i = 0; i < 4; i++) {
		x += DrawKeycap(x, y, items[i].key, a) + 8;
		Fade(a, items[i].what, x, y + 7);
		x += TextWidth(items[i].what, f) + 26;
	}
}

void HudDraw(const char *title, const char *subtitle) {
	blinkTick++;
	DrawRectA(0, WORLD_H - 54, WORLD_W, 54, 0, 0, 0, 0.55f);        // top bar
	DrawRectA(0, WORLD_H - 56, WORLD_W, 2, 0.95f, 0.60f, 0.15f, 0.8f);
	glColor3f(1.0f, 0.78f, 0.35f);
	DrawText(18, WORLD_H - 30, title, GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.72f, 0.72f, 0.80f);
	DrawText(18, WORLD_H - 48, subtitle, GLUT_BITMAP_HELVETICA_12);
	OilBar();
	ControlsTip();
}
