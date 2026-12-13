#include "hit_fx.h"
#include "config.h"
#include "shapes.h"

static const int FLASH_FRAMES = 24;
static int flash = 0;

void HitFxReset()  { flash = 0; }
void HitFxUpdate() { if (flash > 0) flash--; }

void HitFxTrigger(Player &p, float enemyCenterX) {
	float dir = (p.x + p.w / 2 < enemyCenterX) ? -1.0f : 1.0f;   // away from the enemy
	p.knockVx = dir * KNOCK_SPEED;
	p.knockFrames = KNOCK_FRAMES;
	p.vy = KNOCK_HOP;
	p.onGround = false;
	flash = FLASH_FRAMES;
}

void HitFxDraw() {
	if (flash <= 0) return;
	float a = 0.45f * flash / FLASH_FRAMES;
	DrawRectA(0, 0, WORLD_W, WORLD_H, 0.9f, 0.05f, 0.05f, a);
}
