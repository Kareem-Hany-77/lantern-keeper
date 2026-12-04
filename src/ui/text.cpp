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

void DrawTextCentered(float cx, float y, const char *str, void *font) {
	if (!font) font = GLUT_BITMAP_HELVETICA_18;
	int w = 0;
	for (const char *c = str; *c; c++)
		w += glutBitmapWidth(font, *c);
	DrawText(cx - w / 2.0f, y, str, font);
}
