#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "objects.h"

struct OilDrop {
	float x, y;
	float phase;
	bool  active;
};

static OilDrop drops[MAX_OIL_DROPS];
static int     dropCount = 0;

void ObjectsClear() { dropCount = 0; }

void ObjectAddOil(float x, float y) {
	int slot = -1;
	for (int i = 0; i < dropCount; i++) if (!drops[i].active) { slot = i; break; }   // reuse collected slots
	if (slot < 0) { if (dropCount >= MAX_OIL_DROPS) return; slot = dropCount++; }
	OilDrop &d = drops[slot];
	d.x = x;  d.y = y;
	d.phase = slot * 1.3f;
	d.active = true;
}

int ObjectsOilCount() {
	int n = 0;
	for (int i = 0; i < dropCount; i++) if (drops[i].active) n++;
	return n;
}

void ObjectsLoadTest() {
	ObjectsClear();
	ObjectAddOil(225, 175);
	ObjectAddOil(455, 255);
	ObjectAddOil(675, 335);
	ObjectAddOil(400, 85);
	ObjectAddOil(720, 85);
}

void ObjectsUpdate() {
	for (int i = 0; i < dropCount; i++) drops[i].phase += 0.08f;
}

int ObjectsCollectOil(const Player &p) {
	int n = 0;
	for (int i = 0; i < dropCount; i++) {
		OilDrop &d = drops[i];
		if (!d.active) continue;
		float cy = d.y + sinf(d.phase) * 3.0f;
		bool hit = p.x < d.x + 8 && p.x + p.w > d.x - 8 &&
		           p.y < cy + 10 && p.y + p.h > cy - 9;
		if (hit) { d.active = false; n++; }
	}
	return n;
}

static void DrawDrop(float x, float y) {
	glColor3f(1.0f, 0.55f, 0.10f);
	glBegin(GL_TRIANGLES);                       // pointed top
		glVertex2f(x - 6, y + 2);
		glVertex2f(x + 6, y + 2);
		glVertex2f(x,     y + 14);
	glEnd();
	glBegin(GL_TRIANGLE_FAN);                    // round bottom
		glVertex2f(x, y - 2);
		for (int i = 0; i <= 16; i++) {
			float a = i * 6.2831853f / 16;
			glVertex2f(x + cosf(a) * 7, y - 2 + sinf(a) * 7);
		}
	glEnd();
	glColor3f(1.0f, 0.88f, 0.55f);               // shine
	glBegin(GL_QUADS);
		glVertex2f(x - 4, y - 1);  glVertex2f(x - 1, y - 1);
		glVertex2f(x - 1, y + 3);  glVertex2f(x - 4, y + 3);
	glEnd();
}

void ObjectsDraw() {
	for (int i = 0; i < dropCount; i++)
		if (drops[i].active) DrawDrop(drops[i].x, drops[i].y + sinf(drops[i].phase) * 3.0f);
}
