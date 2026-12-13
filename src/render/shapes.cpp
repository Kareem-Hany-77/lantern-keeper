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

void DrawPanel(float x, float y, float w, float h) {
	DrawRectA(x, y, w, h, 0.07f, 0.07f, 0.11f, 0.96f);
	glColor3f(0.95f, 0.60f, 0.15f);
	DrawRect(x, y + h - 4, w, 4);
	glColor3f(0.35f, 0.35f, 0.45f);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x, y);  glVertex2f(x + w, y);  glVertex2f(x + w, y + h);  glVertex2f(x, y + h);
	glEnd();
}
