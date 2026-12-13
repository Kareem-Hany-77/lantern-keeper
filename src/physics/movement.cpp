#include "movement.h"
#include "platform.h"
#include "input.h"
#include "config.h"
#include "sound.h"

static bool Overlaps(const Player &p, const Platform &q) {
	return p.x < q.x + q.w && p.x + p.w > q.x &&
	       p.y < q.y + q.h && p.y + p.h > q.y;
}

static void ReadInput(Player &p) {
	p.vx = 0;
	if (InputLeft())  { p.vx = -MOVE_SPEED; p.facing = -1; }
	if (InputRight()) { p.vx =  MOVE_SPEED; p.facing =  1; }
	if (InputJump() && p.onGround) {
		p.vy = JUMP_SPEED;
		p.onGround = false;
		SoundPlay(SFX_JUMP);
	}
	if (p.knockFrames > 0) { p.vx = p.knockVx;  p.knockFrames--; }   // hit: pushed back
}

static void MoveX(Player &p) {
	p.x += p.vx;
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &q = gPlatforms[i];
		if (!Overlaps(p, q)) continue;
		if (p.vx > 0) p.x = q.x - p.w;
		else if (p.vx < 0) p.x = q.x + q.w;
	}
	if (p.x < 0) p.x = 0;
	if (p.x + p.w > WORLD_W) p.x = WORLD_W - p.w;
}

static void MoveY(Player &p) {
	p.vy -= GRAVITY;
	if (p.vy < -MAX_FALL) p.vy = -MAX_FALL;

	p.y += p.vy;
	p.onGround = false;
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &q = gPlatforms[i];
		if (!Overlaps(p, q)) continue;
		if (p.vy < 0) { p.y = q.y + q.h; p.vy = 0; p.onGround = true; }   // landed
		else if (p.vy > 0) { p.y = q.y - p.h; p.vy = 0; }                  // hit ceiling
	}
	if (p.y + p.h > WORLD_H) { p.y = WORLD_H - p.h; p.vy = 0; }
}

void MovePlayer(Player &p) {
	ReadInput(p);
	MoveX(p);
	MoveY(p);
}
