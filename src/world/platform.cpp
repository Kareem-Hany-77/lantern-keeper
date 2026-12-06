#include <windows.h>
#include <gl/gl.h>
#include "platform.h"
#include "config.h"
#include "shapes.h"

Platform gPlatforms[MAX_PLATFORMS];
int      gPlatformCount = 0;

void PlatformsClear() { gPlatformCount = 0; }

void PlatformAdd(float x, float y, float w, float h) {
	if (gPlatformCount >= MAX_PLATFORMS) return;
	Platform &p = gPlatforms[gPlatformCount++];
	p.x = x;  p.y = y;  p.w = w;  p.h = h;
}

// Stone bricks: rows of 10 px, vertical joints every 30 px (shifted on odd rows)
static void DrawBricks(const Platform &p) {
	glColor3f(0.17f, 0.16f, 0.22f);
	glBegin(GL_LINES);
	int row = 0;
	for (float y = p.y; y < p.y + p.h; y += 10, row++) {
		glVertex2f(p.x, y);  glVertex2f(p.x + p.w, y);
		float yTop = (y + 10 < p.y + p.h) ? y + 10 : p.y + p.h;
		for (float x = p.x + ((row % 2) ? 15.0f : 30.0f); x < p.x + p.w; x += 30) {
			glVertex2f(x, y);  glVertex2f(x, yTop);
		}
	}
	glEnd();
}

void PlatformsDraw() {
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &p = gPlatforms[i];
		glColor3f(0.30f, 0.28f, 0.37f);
		DrawRect(p.x, p.y, p.w, p.h);
		DrawBricks(p);
		glColor3f(0.18f, 0.42f, 0.30f);                 // moss on top
		DrawRect(p.x, p.y + p.h - 4, p.w, 4);
	}
}

void PlatformsLoadTest() {
	PlatformsClear();
	PlatformAdd(0,   0,   WORLD_W, 60);   // floor
	PlatformAdd(150, 140, 150,     20);
	PlatformAdd(380, 220, 150,     20);
	PlatformAdd(600, 300, 150,     20);
}
