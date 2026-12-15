#include <windows.h>
#include <gl/gl.h>
#include "platform.h"
#include "config.h"
#include "shapes.h"
#include "texture.h"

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

static unsigned int rockTex = 0;
static bool rockTried = false;
static const float ROCK = 128.0f;                       // size of one rock texture tile in px

// Rock texture: the picture repeats, so it keeps the same scale on every platform
static void DrawRock(const Platform &p) {
	float u0 = p.x / ROCK, u1 = (p.x + p.w) / ROCK, v0 = p.y / ROCK, v1 = (p.y + p.h) / ROCK;
	glColor3f(1, 1, 1);
	TextureOn(rockTex);
	glBegin(GL_QUADS);
		glTexCoord2f(u0, v0);  glVertex2f(p.x,       p.y);
		glTexCoord2f(u1, v0);  glVertex2f(p.x + p.w, p.y);
		glTexCoord2f(u1, v1);  glVertex2f(p.x + p.w, p.y + p.h);
		glTexCoord2f(u0, v1);  glVertex2f(p.x,       p.y + p.h);
	glEnd();
	TextureOff();
}

// Depth: dark underside, lit top edge, and mossy tufts hanging over the edge
static void DrawShading(const Platform &p) {
	DrawRectA(p.x, p.y, p.w, 6, 0, 0, 0.05f, 0.45f);                       // shadow at the bottom
	DrawRectA(p.x, p.y + p.h - 7, p.w, 3, 0.55f, 0.90f, 0.60f, 0.25f);     // light catching the top
	glColor3f(0.20f, 0.46f, 0.30f);
	DrawRect(p.x, p.y + p.h - 5, p.w, 5);                                  // moss on top
	glColor3f(0.30f, 0.62f, 0.38f);
	DrawRect(p.x, p.y + p.h - 2, p.w, 2);
	glColor3f(0.20f, 0.46f, 0.30f);
	for (float x = p.x + 4; x < p.x + p.w - 6; x += 11) {                  // tufts dripping down
		float len = 3.0f + (float)(((int)x * 7) % 9);
		if (len > p.h - 6) len = p.h - 6;
		DrawRect(x, p.y + p.h - 5 - len, 4, len);
	}
	DrawRectA(p.x, p.y, 2, p.h, 0, 0, 0.05f, 0.35f);                       // dark side edges
	DrawRectA(p.x + p.w - 2, p.y, 2, p.h, 0, 0, 0.05f, 0.35f);
}

void PlatformsPreload() {
	if (!rockTried) { rockTried = true;  rockTex = TextureLoad("assets/rock.tga", true); }
}

void PlatformsDraw() {
	PlatformsPreload();
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &p = gPlatforms[i];
		if (rockTex) { DrawRock(p);  DrawShading(p);  continue; }
		glColor3f(0.30f, 0.28f, 0.37f);                 // texture missing: flat bricks
		DrawRect(p.x, p.y, p.w, p.h);
		DrawBricks(p);
		glColor3f(0.18f, 0.42f, 0.30f);
		DrawRect(p.x, p.y + p.h - 4, p.w, 4);
	}
}
