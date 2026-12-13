#include <math.h>
#include "enemy_ai.h"
#include "enemy.h"
#include "platform.h"
#include "config.h"

static float speedMul = 1.0f;
void EnemiesSetSpeedMul(float m) { speedMul = m; }

static bool Overlaps(const Enemy &e, const Platform &q) {
	return e.x < q.x + q.w && e.x + e.w > q.x &&
	       e.y < q.y + q.h && e.y + e.h > q.y;
}

static bool SolidAt(float px, float py) {
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &q = gPlatforms[i];
		if (px >= q.x && px <= q.x + q.w && py >= q.y && py <= q.y + q.h) return true;
	}
	return false;
}

// ---- light: inside the lit circle -> frozen ----
static void UpdateFreeze(Enemy &e, const Player &p, float lx, float ly, float lr) {
	float dx = e.x + e.w / 2 - lx, dy = e.y + e.h / 2 - ly;
	bool lit = sqrtf(dx * dx + dy * dy) < lr * FREEZE_FACTOR;
	e.frozenFrames = lit ? e.frozenFrames + 1 : 0;       // only light can dissolve an enemy
	e.frozen = lit;
	if (e.type == ENEMY_GHOST) {                          // ghosts also freeze while you face them
		float side = e.x + e.w / 2 - (p.x + p.w / 2);
		if (side * p.facing > 0) e.frozen = true;
	}
}

// ---- crawler: walks on platforms, turns at edges and walls ----
static void MoveCrawlerY(Enemy &e) {
	e.vy -= GRAVITY;
	if (e.vy < -MAX_FALL) e.vy = -MAX_FALL;
	e.y += e.vy;
	e.onGround = false;
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &q = gPlatforms[i];
		if (!Overlaps(e, q)) continue;
		if (e.vy < 0) { e.y = q.y + q.h; e.vy = 0; e.onGround = true; }
		else          { e.y = q.y - e.h; e.vy = 0; }
	}
}

static void MoveCrawlerX(Enemy &e) {
	if (e.frozen || !e.onGround) return;
	float probeX = (e.dir > 0) ? e.x + e.w + 2 : e.x - 2;
	if (!SolidAt(probeX, e.y - 2)) { e.dir = -e.dir; return; }      // edge ahead: turn

	e.x += e.dir * CRAWLER_SPEED * speedMul;
	for (int i = 0; i < gPlatformCount; i++) {
		const Platform &q = gPlatforms[i];
		if (!Overlaps(e, q)) continue;
		e.x = (e.dir > 0) ? q.x - e.w : q.x + q.w;                   // wall: push out and turn
		e.dir = -e.dir;
	}
	if (e.x < 0)               { e.x = 0;               e.dir = 1; }
	if (e.x + e.w > WORLD_W)   { e.x = WORLD_W - e.w;   e.dir = -1; }
}

// ---- bat: flies toward the player while in the dark ----
static void MoveBat(Enemy &e, const Player &p) {
	if (e.frozen) return;
	float dx = p.x + p.w / 2 - (e.x + e.w / 2);
	float dy = p.y + p.h / 2 - (e.y + e.h / 2);
	float dist = sqrtf(dx * dx + dy * dy);
	if (dist < BAT_RANGE && dist > 1.0f) {
		e.x += dx / dist * BAT_SPEED * speedMul;
		e.y += dy / dist * BAT_SPEED * speedMul;
		e.dir = (dx >= 0) ? 1 : -1;
	} else {
		e.y += sinf(e.phase) * 0.6f;                                 // idle hover
	}
}

// ---- ghost: drifts through walls toward you, but only while your back is turned ----
static void MoveGhost(Enemy &e, const Player &p) {
	if (e.frozen) return;
	float dx = p.x + p.w / 2 - (e.x + e.w / 2);
	float dy = p.y + p.h / 2 - (e.y + e.h / 2);
	float dist = sqrtf(dx * dx + dy * dy);
	if (dist < 1.0f) return;
	e.x += dx / dist * GHOST_SPEED * speedMul;
	e.y += dy / dist * GHOST_SPEED * speedMul;
	e.dir = (dx >= 0) ? 1 : -1;
}

void EnemiesUpdate(const Player &p, float lx, float ly, float lr) {
	for (int i = 0; i < gEnemyCount; i++) {
		Enemy &e = gEnemies[i];
		e.phase += 0.1f;
		UpdateFreeze(e, p, lx, ly, lr);
		if (e.type == ENEMY_CRAWLER)    { MoveCrawlerY(e); MoveCrawlerX(e); }
		else if (e.type == ENEMY_GHOST) { MoveGhost(e, p); }
		else                            { MoveBat(e, p); }
	}
}

int EnemyTouchingPlayer(const Player &p) {
	for (int i = 0; i < gEnemyCount; i++) {
		const Enemy &e = gEnemies[i];
		if (p.x < e.x + e.w && p.x + p.w > e.x &&
		    p.y < e.y + e.h && p.y + p.h > e.y) return i;
	}
	return -1;
}
