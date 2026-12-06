#include <windows.h>
#include <gl/gl.h>
#include "background.h"
#include "config.h"
#include "shapes.h"

static const int TILE = 40;

// Deterministic pseudo-random 0..1 so the cave looks the same every frame
static float Hash(int a, int b) {
	unsigned int h = (unsigned int)a * 73856093u ^ (unsigned int)b * 19349663u;
	h ^= h >> 13;  h *= 1274126177u;  h ^= h >> 16;
	return (h & 1023) / 1023.0f;
}

static void DrawWallTiles() {
	for (int ty = 0; ty < (int)WORLD_H / TILE; ty++) {
		for (int tx = 0; tx < (int)WORLD_W / TILE; tx++) {
			float v = 0.07f + Hash(tx, ty) * 0.035f;
			glColor3f(v * 0.95f, v * 0.90f, v * 1.25f);
			DrawRect(tx * TILE + 1.0f, ty * TILE + 1.0f, TILE - 2.0f, TILE - 2.0f);
		}
	}
}

static void DrawStalactites() {
	glColor3f(0.11f, 0.10f, 0.16f);
	for (int i = 0; i < 14; i++) {
		float x = 10.0f + i * 56.0f;
		float len = 30.0f + Hash(i, 99) * 55.0f;
		glBegin(GL_TRIANGLES);
			glVertex2f(x,        WORLD_H);
			glVertex2f(x + 34.0f, WORLD_H);
			glVertex2f(x + 17.0f, WORLD_H - len);
		glEnd();
	}
}

void BackgroundDraw() {
	DrawWallTiles();
	DrawStalactites();
}
