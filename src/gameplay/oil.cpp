#include "oil.h"
#include "config.h"

static float oil = OIL_MAX;
static float drainMul = 1.0f;

void  OilInit()            { oil = OIL_MAX; }
void  OilSetDrainMul(float m) { drainMul = m; }
bool  OilEmpty()           { return oil <= 0; }
float OilLevel()           { return oil / OIL_MAX; }

void OilAdd(float amount) {
	oil += amount;
	if (oil > OIL_MAX) oil = OIL_MAX;
	if (oil < 0) oil = 0;
}

void OilUpdate() {
	oil -= OIL_DRAIN * drainMul;
	if (oil < 0) oil = 0;
}

float OilLightRadius() {
	return LIGHT_MIN_R + (LIGHT_MAX_R - LIGHT_MIN_R) * OilLevel();
}
