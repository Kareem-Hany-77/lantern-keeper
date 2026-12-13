#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "door.h"
#include "shapes.h"

static bool  active = false;
static float dx = 0, dy = 0;
static const float DW = 30.0f, DH = 48.0f;

void DoorClear() { active = false; }
void DoorSet(float cellX, float cellY) { active = true;  dx = cellX + 5; dy = cellY; }

void DoorDraw() {
	if (!active) return;
	glColor3f(0.30f, 0.24f, 0.18f);                  // stone frame
	DrawRect(dx - 4, dy, DW + 8, DH + 4);
	glColor3f(0.80f, 0.48f, 0.14f);                  // warm doorway
	DrawRect(dx, dy, DW, DH);
	glColor3f(1.0f, 0.88f, 0.45f);                   // inner glow strip
	DrawRect(dx + 6, dy + 6, DW - 12, DH - 12);
}

void DoorDrawGlow() {
	if (!active) return;
	const int SEG = 24;
	float cx = dx + DW / 2, cy = dy + DH / 2, r = 70.0f;
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);               // additive light
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(1.0f, 0.70f, 0.25f, 0.32f);
	glVertex2f(cx, cy);
	glColor4f(1.0f, 0.60f, 0.15f, 0.0f);
	for (int i = 0; i <= SEG; i++) {
		float a = i * 6.2831853f / SEG;
		glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
	}
	glEnd();
	glDisable(GL_BLEND);
}

bool DoorTouched(const Player &p) {
	return active && p.x < dx + DW && p.x + p.w > dx &&
	       p.y < dy + DH && p.y + p.h > dy;
}
