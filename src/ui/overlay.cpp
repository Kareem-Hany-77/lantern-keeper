#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "overlay.h"
#include "config.h"
#include "shapes.h"
#include "text.h"

static void Panel() {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0.0f, 0.0f, 0.0f, 0.72f);
	DrawRect(WORLD_W / 2 - 270, WORLD_H / 2 - 55, 540, 115);
	glDisable(GL_BLEND);
}

void OverlayLost() {
	Panel();
	glColor3f(1.0f, 0.45f, 0.30f);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 + 15, "YOUR LANTERN WENT OUT", GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.85f, 0.85f, 0.85f);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 - 25, "R = retry        ESC = menu");
}

void OverlayWon(bool lastLevel) {
	Panel();
	glColor3f(0.45f, 0.95f, 0.55f);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 + 15,
	                 lastLevel ? "ALL LEVELS COMPLETE!" : "LEVEL COMPLETE", GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.85f, 0.85f, 0.85f);
	DrawTextCentered(WORLD_W / 2, WORLD_H / 2 - 25,
	                 lastLevel ? "R = replay        ESC = menu"
	                           : "ENTER = next level        R = replay        ESC = menu");
}
