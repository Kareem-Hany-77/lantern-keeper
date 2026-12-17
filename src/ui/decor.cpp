#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "decor.h"
#include "config.h"
#include "shapes.h"

float UiTime() {
	static DWORD start = 0;
	DWORD now = GetTickCount();
	if (!start) start = now;
	return (now - start) / 1000.0f;
}

static float Hash(int a, int b) {                       // 0..1, always the same for the same numbers
	unsigned int h = (unsigned int)a * 73856093u ^ (unsigned int)b * 19349663u;
	h ^= h >> 13;  h *= 1274126177u;  h ^= h >> 16;
	return (h & 1023) / 1023.0f;
}

static float Flicker(float t, float seed) {             // 0.7 .. 1.0, like a candle
	return 0.85f + 0.09f * sinf(t * 5.3f + seed) + 0.06f * sinf(t * 13.1f + seed * 2.0f);
}

void DrawVignette(float strength) {
	const float EDGE = 190.0f;
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBegin(GL_QUADS);
		glColor4f(0, 0, 0.02f, strength);  glVertex2f(0, 0);        glVertex2f(0, WORLD_H);
		glColor4f(0, 0, 0.02f, 0);         glVertex2f(EDGE, WORLD_H);  glVertex2f(EDGE, 0);
		glColor4f(0, 0, 0.02f, 0);         glVertex2f(WORLD_W - EDGE, 0);  glVertex2f(WORLD_W - EDGE, WORLD_H);
		glColor4f(0, 0, 0.02f, strength);  glVertex2f(WORLD_W, WORLD_H);  glVertex2f(WORLD_W, 0);
		glColor4f(0, 0, 0.02f, strength);  glVertex2f(0, WORLD_H);  glVertex2f(WORLD_W, WORLD_H);
		glColor4f(0, 0, 0.02f, 0);         glVertex2f(WORLD_W, WORLD_H - 150);  glVertex2f(0, WORLD_H - 150);
		glColor4f(0, 0, 0.02f, 0);         glVertex2f(0, 120);  glVertex2f(WORLD_W, 120);
		glColor4f(0, 0, 0.02f, strength);  glVertex2f(WORLD_W, 0);  glVertex2f(0, 0);
	glEnd();
	glDisable(GL_BLEND);
}

void DrawEmbers(float time) {
	const int COUNT = 46;
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	for (int i = 0; i < COUNT; i++) {
		float period = 7.0f + Hash(i, 1) * 8.0f;                         // seconds to rise from bottom to top
		float t = fmodf(time / period + Hash(i, 2), 1.0f);               // 0..1 along its life
		float x = Hash(i, 3) * WORLD_W + sinf(time * 0.8f + i) * 22.0f;
		float y = -10.0f + t * (WORLD_H + 20.0f);
		float life = sinf(t * 3.14159f);                                  // fades in and out
		float twinkle = 0.55f + 0.45f * sinf(time * (3.0f + Hash(i, 4) * 4.0f) + i * 1.7f);
		float a = life * twinkle;
		float s = 1.4f + Hash(i, 5) * 2.0f;
		float warm = Hash(i, 6);                                          // orange .. yellow
		DrawGlow(x, y, s * 4.5f, s * 4.5f, 1.0f, 0.45f + warm * 0.4f, 0.12f + warm * 0.1f, 0.35f * a);   // halo
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glColor4f(1.0f, 0.80f + warm * 0.15f, 0.45f, 0.95f * a);
		DrawRect(x - s / 2, y - s / 2, s, s);                             // bright core
	}
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);
}

void DrawLantern(float cx, float cy, float s, float time) {
	float fl = Flicker(time, 0.0f);
	DrawGlow(cx, cy, 130 * s, 130 * s, 1.0f, 0.55f, 0.12f, 0.20f * fl);
	DrawGlow(cx, cy, 62 * s, 70 * s, 1.0f, 0.80f, 0.40f, 0.30f * fl);

	glColor3f(0.30f, 0.22f, 0.14f);
	DrawRect(cx - 1.2f * s, cy + 38 * s, 2.4f * s, 40 * s);                // chain
	glLineWidth(2.5f * s > 1 ? 2.5f * s : 1.0f);                            // carrying ring
	glBegin(GL_LINE_STRIP);
	for (int i = 0; i <= 14; i++) {
		float a = 3.14159f * i / 14;
		glVertex2f(cx + cosf(a) * 11 * s, cy + 36 * s + sinf(a) * 12 * s);
	}
	glEnd();
	glLineWidth(1.0f);

	glColor3f(0.42f, 0.30f, 0.16f);                                         // cap
	glBegin(GL_QUADS);
		glVertex2f(cx - 17 * s, cy + 26 * s);  glVertex2f(cx + 17 * s, cy + 26 * s);
		glVertex2f(cx + 9 * s,  cy + 37 * s);  glVertex2f(cx - 9 * s,  cy + 37 * s);
	glEnd();
	glColor3f(0.62f, 0.44f, 0.20f);
	DrawRect(cx - 17 * s, cy + 24 * s, 34 * s, 3 * s);

	glBegin(GL_QUADS);                                                      // glass: lit from within
		glColor3f(1.0f, 0.88f, 0.50f);  glVertex2f(cx - 13 * s, cy + 24 * s);  glVertex2f(cx + 13 * s, cy + 24 * s);
		glColor3f(1.0f, 0.55f, 0.15f);  glVertex2f(cx + 13 * s, cy - 24 * s);  glVertex2f(cx - 13 * s, cy - 24 * s);
	glEnd();
	glColor3f(1.0f, 0.97f, 0.80f);                                          // flame
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(cx, cy - 8 * s);
	float tip = cy + (17.0f + 3.0f * sinf(time * 9.0f)) * s;
	glVertex2f(cx - 6 * s, cy - 14 * s);  glVertex2f(cx - 4 * s, cy);  glVertex2f(cx, tip);
	glVertex2f(cx + 4 * s, cy);  glVertex2f(cx + 6 * s, cy - 14 * s);  glVertex2f(cx, cy - 18 * s);  glVertex2f(cx - 6 * s, cy - 14 * s);
	glEnd();

	glColor3f(0.30f, 0.20f, 0.11f);                                         // frame bars + base
	DrawRect(cx - 14 * s, cy - 25 * s, 3 * s, 50 * s);
	DrawRect(cx + 11 * s, cy - 25 * s, 3 * s, 50 * s);
	DrawRect(cx - 1 * s,  cy - 25 * s, 2 * s, 50 * s);
	glColor3f(0.42f, 0.30f, 0.16f);
	DrawRect(cx - 17 * s, cy - 32 * s, 34 * s, 8 * s);
	glColor3f(0.62f, 0.44f, 0.20f);
	DrawRect(cx - 17 * s, cy - 25 * s, 34 * s, 1.6f * s);
}

void DrawDivider(float cx, float y, float half) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBegin(GL_QUADS);
		glColor4f(1.0f, 0.72f, 0.25f, 0.0f);   glVertex2f(cx - half, y - 0.8f);  glVertex2f(cx - half, y + 0.8f);
		glColor4f(1.0f, 0.72f, 0.25f, 0.9f);   glVertex2f(cx - 9, y + 0.8f);     glVertex2f(cx - 9, y - 0.8f);
		glColor4f(1.0f, 0.72f, 0.25f, 0.9f);   glVertex2f(cx + 9, y - 0.8f);     glVertex2f(cx + 9, y + 0.8f);
		glColor4f(1.0f, 0.72f, 0.25f, 0.0f);   glVertex2f(cx + half, y + 0.8f);  glVertex2f(cx + half, y - 0.8f);
	glEnd();
	glDisable(GL_BLEND);
	glColor3f(1.0f, 0.78f, 0.30f);
	DrawDiamond(cx, y, 4.5f);
}

void DrawMenuAmbience(float time) {
	float fl = Flicker(time, 1.0f);
	DrawGlow(WORLD_W / 2, WORLD_H * 0.58f, 520, 300, 1.0f, 0.50f, 0.12f, 0.13f * fl);   // warm light in the middle of the cave
	DrawVignette(0.80f);
	DrawEmbers(time);
}
