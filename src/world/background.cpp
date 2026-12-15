#include <windows.h>
#include <gl/gl.h>
#include "background.h"
#include "config.h"
#include "shapes.h"
#include "texture.h"

static const int TILE = 40;

// Deterministic pseudo-random 0..1 so the cave looks the same every frame
static float Hash(int a, int b) {
	unsigned int h = (unsigned int)a * 73856093u ^ (unsigned int)b * 19349663u;
	h ^= h >> 13;  h *= 1274126177u;  h ^= h >> 16;
	return (h & 1023) / 1023.0f;
}

static void DrawWallTiles() {
	for (int ty = 0; ty <= (int)(WORLD_H / TILE); ty++) {
		for (int tx = 0; tx < (int)(WORLD_W / TILE); tx++) {
			float v = 0.07f + Hash(tx, ty) * 0.035f;
			glColor3f(v * 0.95f, v * 0.90f, v * 1.25f);
			DrawRect(tx * TILE + 1.0f, ty * TILE + 1.0f, TILE - 2.0f, TILE - 2.0f);
		}
	}
}

static void DrawStalactites() {
	glColor3f(0.11f, 0.10f, 0.16f);
	for (float x = 10.0f; x < WORLD_W; x += 56.0f) {
		int i = (int)(x / 56.0f);
		float len = 30.0f + Hash(i, 99) * 55.0f;
		glBegin(GL_TRIANGLES);
			glVertex2f(x,        WORLD_H);
			glVertex2f(x + 34.0f, WORLD_H);
			glVertex2f(x + 17.0f, WORLD_H - len);
		glEnd();
	}
}

// The cave picture (assets/cave_bg.tga) stretched over the whole screen
static unsigned int bgTex = 0;
static bool bgTried = false;

static void DrawPicture() {
	glColor3f(1, 1, 1);
	TextureOn(bgTex);
	glBegin(GL_QUADS);
		glTexCoord2f(0, 0);  glVertex2f(0,       0);
		glTexCoord2f(1, 0);  glVertex2f(WORLD_W, 0);
		glTexCoord2f(1, 1);  glVertex2f(WORLD_W, WORLD_H);
		glTexCoord2f(0, 1);  glVertex2f(0,       WORLD_H);
	glEnd();
	TextureOff();
}

void BackgroundPreload() {
	if (!bgTried) { bgTried = true;  bgTex = TextureLoad("assets/cave_bg.tga", false); }
}

void BackgroundDraw() {
	BackgroundPreload();
	if (bgTex) { DrawPicture();  return; }
	DrawWallTiles();                 // picture missing: the old stone tiles
	DrawStalactites();
}
