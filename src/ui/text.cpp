#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "text.h"

void DrawText(float x, float y, const char *str, void *font) {
	if (!font) font = GLUT_BITMAP_HELVETICA_18;
	glRasterPos2f(x, y);
	for (const char *c = str; *c; c++)
		glutBitmapCharacter(font, *c);
}

// Bitmap fonts are always drawn in screen pixels, but positions here are world units.
// When the window is bigger than the world (fullscreen) one world unit is several pixels,
// so a text width in pixels has to be divided by that scale or centred text lands left of centre.
static float PixelsPerUnit() {
	GLint vp[4];
	GLdouble proj[16];
	glGetIntegerv(GL_VIEWPORT, vp);
	glGetDoublev(GL_PROJECTION_MATRIX, proj);
	float orthoW = (proj[0] != 0.0) ? (float)(2.0 / proj[0]) : (float)vp[2];   // width of the view in world units
	float s = (orthoW > 0.0f) ? vp[2] / orthoW : 1.0f;
	return s > 0.01f ? s : 1.0f;
}

float TextWidth(const char *str, void *font) {
	if (!font) font = GLUT_BITMAP_HELVETICA_18;
	int w = 0;
	for (const char *c = str; *c; c++) w += glutBitmapWidth(font, *c);
	return w / PixelsPerUnit();                      // in world units
}

void DrawTextCentered(float cx, float y, const char *str, void *font) {
	DrawText(cx - TextWidth(str, font) / 2.0f, y, str, font);
}

// Centred both ways on (cx, cy). The letter height is in pixels, so it is converted to world units too.
void DrawTextMiddle(float cx, float cy, const char *str, void *font) {
	if (!font) font = GLUT_BITMAP_HELVETICA_18;
	float capPx = 13.0f;                              // capital letter height of the default font
	if (font == GLUT_BITMAP_HELVETICA_12)    capPx = 9.0f;
	if (font == GLUT_BITMAP_TIMES_ROMAN_24)  capPx = 17.0f;
	DrawTextCentered(cx, cy - capPx / 2.0f / PixelsPerUnit(), str, font);
}
