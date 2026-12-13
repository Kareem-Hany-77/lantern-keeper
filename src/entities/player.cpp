#include "player.h"
#include "config.h"
#include "sprite.h"

void PlayerInit(Player &p, float x, float y) {
	p.x = x;  p.y = y;
	p.w = PLAYER_WIDTH;  p.h = PLAYER_HEIGHT;
	p.vx = 0;  p.vy = 0;
	p.onGround = false;
	p.facing = 1;
	p.knockVx = 0;  p.knockFrames = 0;
}

// Pixel-art explorer: jump pose in the air, two walking poses on the ground
void PlayerDraw(const Player &p) {
	const Sprite *s = &SPR_PLAYER_IDLE;
	if (!p.onGround)                                   s = &SPR_PLAYER_JUMP;
	else if (p.vx != 0 && ((int)(p.x / 12)) % 2 == 1)  s = &SPR_PLAYER_WALK;
	DrawSprite(*s, p.x, p.y, 2.0f, p.facing < 0);
}
