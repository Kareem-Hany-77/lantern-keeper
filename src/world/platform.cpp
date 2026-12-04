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

void PlatformsDraw() {
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &p = gPlatforms[i];
		glColor3f(0.30f, 0.30f, 0.38f);
		DrawRect(p.x, p.y, p.w, p.h);
		glColor3f(0.45f, 0.45f, 0.55f);               // lighter top edge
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
