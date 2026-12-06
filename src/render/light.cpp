#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "light.h"

static const int SEGMENTS = 48;

// One dark ring from radius r0 (alpha a0) to radius r1 (alpha a1); alpha is blended smoothly
static void DarkRing(float cx, float cy, float r0, float a0, float r1, float a1) {
	glBegin(GL_TRIANGLE_STRIP);
	for (int i = 0; i <= SEGMENTS; i++) {
		float a = i * 6.2831853f / SEGMENTS;
		float c = cosf(a), s = sinf(a);
		glColor4f(0.0f, 0.0f, 0.02f, a0);  glVertex2f(cx + c * r0, cy + s * r0);
		glColor4f(0.0f, 0.0f, 0.02f, a1);  glVertex2f(cx + c * r1, cy + s * r1);
	}
	glEnd();
}

static void WarmGlow(float cx, float cy, float r) {
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);                   // additive: adds light
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(1.0f, 0.65f, 0.20f, 0.28f);
	glVertex2f(cx, cy);
	glColor4f(1.0f, 0.55f, 0.10f, 0.0f);
	for (int i = 0; i <= SEGMENTS; i++) {
		float a = i * 6.2831853f / SEGMENTS;
		glVertex2f(cx + cosf(a) * r * 0.85f, cy + sinf(a) * r * 0.85f);
	}
	glEnd();
}

void LightDraw(float cx, float cy, float r) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// layered translucent rings: clear in the middle, nearly black outside
	DarkRing(cx, cy, 0.0f,     0.00f, r * 0.45f, 0.12f);
	DarkRing(cx, cy, r * 0.45f, 0.12f, r * 0.80f, 0.55f);
	DarkRing(cx, cy, r * 0.80f, 0.55f, r,         0.93f);
	DarkRing(cx, cy, r,         0.93f, 2000.0f,   0.93f);   // everything beyond the light

	WarmGlow(cx, cy, r);
	glDisable(GL_BLEND);
}
