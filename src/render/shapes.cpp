#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "shapes.h"

void DrawRect(float x, float y, float w, float h) {
	glBegin(GL_QUADS);
		glVertex2f(x,     y);
		glVertex2f(x + w, y);
		glVertex2f(x + w, y + h);
		glVertex2f(x,     y + h);
	glEnd();
}

void DrawRectA(float x, float y, float w, float h, float r, float g, float b, float a) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(r, g, b, a);
	DrawRect(x, y, w, h);
	glDisable(GL_BLEND);
}

void DrawStar(float cx, float cy, float r) {
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(cx, cy);
	for (int i = 0; i <= 10; i++) {
		float ang = 1.5707963f + i * 0.6283185f;
		float rad = (i % 2 == 0) ? r : r * 0.45f;
		glVertex2f(cx + cosf(ang) * rad, cy + sinf(ang) * rad);
	}
	glEnd();
}

void DrawGlow(float cx, float cy, float rx, float ry, float r, float g, float b, float a) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);                       // added: makes things brighter
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(r, g, b, a);
	glVertex2f(cx, cy);
	glColor4f(r, g, b, 0.0f);
	for (int i = 0; i <= 32; i++) {
		float ang = i * 6.2831853f / 32;
		glVertex2f(cx + cosf(ang) * rx, cy + sinf(ang) * ry);
	}
	glEnd();
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);
}

// The 8 corner points of a chamfered rectangle, going round counter-clockwise
static void ChamferPoints(float x, float y, float w, float h, float c, float px[8], float py[8]) {
	if (c > w / 2) c = w / 2;
	if (c > h / 2) c = h / 2;
	float X[8] = { x + c, x + w - c, x + w, x + w, x + w - c, x + c, x, x };
	float Y[8] = { y, y, y + c, y + h - c, y + h, y + h, y + h - c, y + c };
	for (int i = 0; i < 8; i++) { px[i] = X[i];  py[i] = Y[i]; }
}

void DrawChamfered(float x, float y, float w, float h, float cut, const float *top, const float *bot) {
	float px[8], py[8];
	ChamferPoints(x, y, w, h, cut, px, py);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBegin(GL_TRIANGLE_FAN);
	glColor4f((top[0] + bot[0]) / 2, (top[1] + bot[1]) / 2, (top[2] + bot[2]) / 2, (top[3] + bot[3]) / 2);
	glVertex2f(x + w / 2, y + h / 2);
	for (int i = 0; i <= 8; i++) {
		int k = i % 8;
		float t = (py[k] - y) / h;                          // 0 at the bottom edge, 1 at the top
		glColor4f(bot[0] + (top[0] - bot[0]) * t, bot[1] + (top[1] - bot[1]) * t,
		          bot[2] + (top[2] - bot[2]) * t, bot[3] + (top[3] - bot[3]) * t);
		glVertex2f(px[k], py[k]);
	}
	glEnd();
	glDisable(GL_BLEND);
}

void DrawChamferedOutline(float x, float y, float w, float h, float cut, float r, float g, float b, float a, float width) {
	float px[8], py[8];
	ChamferPoints(x, y, w, h, cut, px, py);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glLineWidth(width);
	glColor4f(r, g, b, a);
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 8; i++) glVertex2f(px[i], py[i]);
	glEnd();
	glLineWidth(1.0f);
	glDisable(GL_BLEND);
}

void DrawDiamond(float cx, float cy, float r) {
	glBegin(GL_QUADS);
		glVertex2f(cx - r, cy);  glVertex2f(cx, cy - r);  glVertex2f(cx + r, cy);  glVertex2f(cx, cy + r);
	glEnd();
}

void DrawPanel(float x, float y, float w, float h) {
	const float top[4] = { 0.12f, 0.11f, 0.17f, 1.0f };
	const float bot[4] = { 0.05f, 0.05f, 0.09f, 1.0f };
	DrawGlow(x + w / 2, y + h / 2, w * 0.75f, h * 0.7f, 0.9f, 0.45f, 0.1f, 0.05f);          // faint warm light around it
	DrawChamfered(x, y, w, h, 14, top, bot);
	DrawChamferedOutline(x, y, w, h, 14, 0.80f, 0.55f, 0.18f, 0.95f, 2.0f);                  // gold frame
	DrawChamferedOutline(x + 7, y + 7, w - 14, h - 14, 9, 0.55f, 0.45f, 0.35f, 0.35f, 1.0f); // thin inner line

	glEnable(GL_BLEND);                                                                      // gold bar along the top that fades out to the sides
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBegin(GL_QUADS);
		glColor4f(1.0f, 0.70f, 0.20f, 0.0f);  glVertex2f(x + 14, y + h - 7);
		glColor4f(1.0f, 0.70f, 0.20f, 1.0f);  glVertex2f(x + w / 2, y + h - 7);
		glColor4f(1.0f, 0.70f, 0.20f, 1.0f);  glVertex2f(x + w / 2, y + h - 3);
		glColor4f(1.0f, 0.70f, 0.20f, 0.0f);  glVertex2f(x + 14, y + h - 3);
		glColor4f(1.0f, 0.70f, 0.20f, 1.0f);  glVertex2f(x + w / 2, y + h - 7);
		glColor4f(1.0f, 0.70f, 0.20f, 0.0f);  glVertex2f(x + w - 14, y + h - 7);
		glColor4f(1.0f, 0.70f, 0.20f, 0.0f);  glVertex2f(x + w - 14, y + h - 3);
		glColor4f(1.0f, 0.70f, 0.20f, 1.0f);  glVertex2f(x + w / 2, y + h - 3);
	glEnd();
	glDisable(GL_BLEND);
	glColor3f(1.0f, 0.78f, 0.30f);
	DrawDiamond(x + w / 2, y + h, 6);                                                        // jewel on the top edge
	glColor3f(0.80f, 0.55f, 0.18f);
	DrawDiamond(x + 14, y + 14, 3);                                                          // rivets in the bottom corners
	DrawDiamond(x + w - 14, y + 14, 3);
}
