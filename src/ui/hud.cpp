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

static int blinkTick = 0;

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

void HudDraw(const char *title, const char *subtitle) {
	blinkTick++;
	DrawRectA(0, WORLD_H - 54, WORLD_W, 54, 0, 0, 0, 0.55f);        // top bar
	DrawRectA(0, WORLD_H - 56, WORLD_W, 2, 0.95f, 0.60f, 0.15f, 0.8f);
	glColor3f(1.0f, 0.78f, 0.35f);
	DrawText(18, WORLD_H - 30, title, GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.72f, 0.72f, 0.80f);
	DrawText(18, WORLD_H - 48, subtitle, GLUT_BITMAP_HELVETICA_12);
	OilBar();
}
