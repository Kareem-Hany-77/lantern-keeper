#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "ui.h"
#include "text.h"

void DrawButton(const Button &b, bool selected) {
	// fill
	if (selected) glColor3f(0.85f, 0.50f, 0.10f);   // lantern orange
	else          glColor3f(0.15f, 0.15f, 0.20f);
	glBegin(GL_QUADS);
		glVertex2f(b.x,       b.y);
		glVertex2f(b.x + b.w, b.y);
		glVertex2f(b.x + b.w, b.y + b.h);
		glVertex2f(b.x,       b.y + b.h);
	glEnd();

	// border
	glColor3f(0.60f, 0.60f, 0.65f);
	glBegin(GL_LINE_LOOP);
		glVertex2f(b.x,       b.y);
		glVertex2f(b.x + b.w, b.y);
		glVertex2f(b.x + b.w, b.y + b.h);
		glVertex2f(b.x,       b.y + b.h);
	glEnd();

	// label
	glColor3f(1, 1, 1);
	DrawTextCentered(b.x + b.w / 2, b.y + b.h / 2 - 6, b.label);
}

bool PointInButton(const Button &b, float px, float py) {
	return px >= b.x && px <= b.x + b.w && py >= b.y && py <= b.y + b.h;
}

float DrawKeycap(float x, float y, const char *label, float alpha) {
	void *font = GLUT_BITMAP_HELVETICA_12;
	float w = TextWidth(label, font) + 16.0f, h = 22.0f;
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0.18f, 0.18f, 0.24f, alpha);
	glBegin(GL_QUADS);
		glVertex2f(x, y);  glVertex2f(x + w, y);  glVertex2f(x + w, y + h);  glVertex2f(x, y + h);
	glEnd();
	glColor4f(0.72f, 0.72f, 0.80f, alpha);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x, y);  glVertex2f(x + w, y);  glVertex2f(x + w, y + h);  glVertex2f(x, y + h);
	glEnd();
	glColor4f(1.0f, 1.0f, 1.0f, alpha);
	DrawText(x + 8, y + 7, label, font);
	glDisable(GL_BLEND);
	return w;
}
