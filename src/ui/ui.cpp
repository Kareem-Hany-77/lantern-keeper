#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <math.h>
#include "ui.h"
#include "text.h"
#include "shapes.h"
#include "decor.h"

void DrawButton(const Button &b, bool selected) {
	float t = UiTime();
	float cx = b.x + b.w / 2, cy = b.y + b.h / 2;
	float cut = b.h * 0.22f;                              // corner cut grows with the button

	if (selected) {                                       // lantern light spilling out of the chosen button
		float pulse = 0.85f + 0.15f * sinf(t * 4.0f);
		DrawGlow(cx, cy, b.w * 0.72f, b.h * 1.25f, 1.0f, 0.55f, 0.12f, 0.20f * pulse);
		const float top[4] = { 1.00f, 0.66f, 0.20f, 1.0f };
		const float bot[4] = { 0.72f, 0.33f, 0.08f, 1.0f };
		DrawChamfered(b.x, b.y, b.w, b.h, cut, top, bot);
		DrawChamferedOutline(b.x, b.y, b.w, b.h, cut, 1.0f, 0.90f, 0.55f, 1.0f, 2.0f);
		glColor3f(1.0f, 0.95f, 0.75f);                    // flame markers either side of the label
		DrawDiamond(b.x + b.h * 0.45f, cy, b.h * 0.10f);
		DrawDiamond(b.x + b.w - b.h * 0.45f, cy, b.h * 0.10f);
	} else {
		const float top[4] = { 0.17f, 0.16f, 0.24f, 0.92f };
		const float bot[4] = { 0.08f, 0.08f, 0.13f, 0.92f };
		DrawChamfered(b.x, b.y, b.w, b.h, cut, top, bot);
		DrawChamferedOutline(b.x, b.y, b.w, b.h, cut, 0.62f, 0.50f, 0.34f, 0.75f, 1.5f);
	}

	// label: title font, shrunk if it would not fit inside the button
	float size = b.h * 0.48f;
	float tracking = size * 0.08f;
	float room = b.w - b.h * 1.1f;
	float w = TextWidthSized(b.label, size, true, tracking);
	if (w > room) { size *= room / w;  tracking *= room / w; }
	if (selected) glColor3f(1.0f, 0.98f, 0.90f); else glColor3f(0.92f, 0.86f, 0.74f);
	DrawTextSizedMiddle(cx, cy, b.label, size, true, tracking);
}

bool PointInButton(const Button &b, float px, float py) {
	return px >= b.x && px <= b.x + b.w && py >= b.y && py <= b.y + b.h;
}

float DrawKeycap(float x, float y, const char *label, float alpha) {
	void *font = GLUT_BITMAP_HELVETICA_12;
	float w = TextWidth(label, font) + 18.0f, h = 24.0f;
	const float top[4] = { 0.26f, 0.25f, 0.33f, alpha };
	const float bot[4] = { 0.13f, 0.12f, 0.19f, alpha };
	DrawChamfered(x, y, w, h, 4, top, bot);
	DrawChamferedOutline(x, y, w, h, 4, 0.72f, 0.62f, 0.48f, alpha, 1.0f);
	DrawRectA(x + 4, y + h - 2, w - 8, 1.2f, 1.0f, 0.95f, 0.80f, 0.35f * alpha);      // light catching the top edge
	glColor4f(0.96f, 0.92f, 0.82f, alpha);
	DrawTextMiddle(x + w / 2, y + h / 2, label, font);
	return w;
}
