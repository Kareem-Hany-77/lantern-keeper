#include <windows.h>
#include <gl/gl.h>
#include "shapes.h"

void DrawRect(float x, float y, float w, float h) {
	glBegin(GL_QUADS);
		glVertex2f(x,     y);
		glVertex2f(x + w, y);
		glVertex2f(x + w, y + h);
		glVertex2f(x,     y + h);
	glEnd();
}
