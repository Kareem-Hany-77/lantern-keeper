#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "oil.h"
#include "config.h"
#include "shapes.h"
#include "text.h"

static float oil  = OIL_MAX;
static int   tick = 0;
static float drainMul = 1.0f;

void OilSetDrainMul(float m) { drainMul = m; }

void  OilInit()   { oil = OIL_MAX; tick = 0; }
void  OilAdd(float amount) {          // negative amount = lose oil
	oil += amount;
	if (oil > OIL_MAX) oil = OIL_MAX;
	if (oil < 0) oil = 0;
}
bool  OilEmpty()  { return oil <= 0; }
float OilLevel()  { return oil / OIL_MAX; }

void OilUpdate() {
	tick++;
	oil -= OIL_DRAIN * drainMul;
	if (oil < 0) oil = 0;
}

float OilLightRadius() {
	return LIGHT_MIN_R + (LIGHT_MAX_R - LIGHT_MIN_R) * OilLevel();
}

void OilDrawBar() {
	const float x = WORLD_W - 230, y = WORLD_H - 34, w = 200, h = 14;
	glColor3f(0.85f, 0.85f, 0.85f);
	DrawText(x - 40, y + 1, "OIL", GLUT_BITMAP_HELVETICA_12);

	glColor3f(0.15f, 0.15f, 0.20f);                      // background
	DrawRect(x - 2, y - 2, w + 4, h + 4);

	bool low = OilLevel() < 0.25f;
	bool blink = low && ((tick / 10) % 2 == 0);          // flash when almost empty
	if (blink) glColor3f(1.0f, 0.2f, 0.2f);
	else       glColor3f(0.95f, 0.55f, 0.10f);
	DrawRect(x, y, w * OilLevel(), h);
}
