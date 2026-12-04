#include <windows.h>
#include <gl/gl.h>
#include "player.h"
#include "config.h"
#include "shapes.h"

void PlayerInit(Player &p, float x, float y) {
	p.x = x;  p.y = y;
	p.w = PLAYER_WIDTH;  p.h = PLAYER_HEIGHT;
	p.vx = 0;  p.vy = 0;
	p.onGround = false;
	p.facing = 1;
}

// Placeholder art: purple body, skin head, yellow lantern on the facing side
void PlayerDraw(const Player &p) {
	glColor3f(0.55f, 0.35f, 0.80f);
	DrawRect(p.x, p.y, p.w, p.h - 14);

	glColor3f(0.95f, 0.80f, 0.65f);
	DrawRect(p.x + 4, p.y + p.h - 14, p.w - 8, 14);

	glColor3f(1.0f, 0.85f, 0.10f);
	float lx = (p.facing > 0) ? p.x + p.w : p.x - 8;
	DrawRect(lx, p.y + 12, 8, 10);
}
