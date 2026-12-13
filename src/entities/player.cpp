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

// Explorer sprite (28 x 40, drawn 1:1): jump pose in the air, a two-step walk cycle on the ground
void PlayerDraw(const Player &p) {
	const Sprite *s = &SPR_PLAYER_IDLE;
	if (!p.onGround)      s = &SPR_PLAYER_JUMP;
	else if (p.vx != 0)   s = (((int)(p.x / 10)) % 2 == 0) ? &SPR_PLAYER_WALK : &SPR_PLAYER_WALK2;
	DrawSprite(*s, p.x, p.y, 1.0f, p.facing < 0);
}
