#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "enemy.h"
#include "shapes.h"
#include "sprite.h"

Enemy gEnemies[MAX_ENEMIES];
int   gEnemyCount = 0;

void EnemiesClear() { gEnemyCount = 0; }

int EnemyAdd(EnemyType type, float x, float y) {
	if (gEnemyCount >= MAX_ENEMIES) return -1;
	Enemy &e = gEnemies[gEnemyCount++];
	e.type = type;
	e.x = x;  e.y = y;
	e.w = (type == ENEMY_CRAWLER) ? 30.0f : 26.0f;
	e.h = (type == ENEMY_CRAWLER) ? 22.0f : (type == ENEMY_GHOST) ? 30.0f : 16.0f;
	e.vy = 0;  e.dir = -1;
	e.onGround = false;  e.frozen = false;  e.frozenFrames = 0;
	e.phase = gEnemyCount * 1.7f;
	return gEnemyCount - 1;
}

int EnemiesCount(EnemyType type) {
	int n = 0;
	for (int i = 0; i < gEnemyCount; i++) if (gEnemies[i].type == type) n++;
	return n;
}

int EnemiesPurgeFrozen(int frames) {
	int removed = 0;
	for (int i = 0; i < gEnemyCount; ) {
		if (gEnemies[i].frozenFrames >= frames) {
			gEnemies[i] = gEnemies[gEnemyCount - 1];
			gEnemyCount--;  removed++;
		} else i++;
	}
	return removed;
}

static void DrawCrawler(const Enemy &e) {
	bool step = !e.frozen && ((int)(e.phase * 1.5f)) % 2 == 1;     // legs alternate while walking
	DrawSprite(step ? SPR_CRAWLER_B : SPR_CRAWLER_A, e.x, e.y, 2.0f, e.dir < 0, e.frozen);
}

static void DrawBat(const Enemy &e) {
	bool up = e.frozen || sinf(e.phase * 3.0f) > 0;                // wings flap
	DrawSprite(up ? SPR_BAT_UP : SPR_BAT_DOWN, e.x, e.y, 2.0f, false, e.frozen);
}

static void DrawGhost(const Enemy &e) {
	float bob = e.frozen ? 0.0f : sinf(e.phase * 2.0f) * 2.0f;       // floats up and down, stiff when watched
	bool wave = ((int)(e.phase * 1.2f)) % 2 == 1;                    // ragged hem ripples
	DrawSprite(wave ? SPR_GHOST_B : SPR_GHOST_A, e.x, e.y + bob, 2.0f, e.dir < 0, e.frozen);
}

void EnemiesDraw() {
	for (int i = 0; i < gEnemyCount; i++) {
		if (gEnemies[i].type == ENEMY_CRAWLER)    DrawCrawler(gEnemies[i]);
		else if (gEnemies[i].type == ENEMY_GHOST) DrawGhost(gEnemies[i]);
		else                                      DrawBat(gEnemies[i]);
	}
}

void EnemiesDrawEyes() {
	glColor3f(1.0f, 0.80f, 0.15f);
	for (int i = 0; i < gEnemyCount; i++) {
		const Enemy &e = gEnemies[i];
		if (e.frozen) continue;                       // frozen enemies close their eyes
		if (e.type == ENEMY_GHOST) {                  // pale blue eyes, to tell it from the others
			glColor3f(0.55f, 0.95f, 1.0f);
			DrawRect(e.x + 6, e.y + 14, 4, 6);
			DrawRect(e.x + 16, e.y + 14, 4, 6);
			glColor3f(1.0f, 0.80f, 0.15f);
		} else if (e.type == ENEMY_CRAWLER) {
			float ex = (e.dir > 0) ? e.x + 16 : e.x + 2;
			DrawRect(ex, e.y + 8, 4, 4);
			DrawRect(ex + 6, e.y + 8, 4, 4);
		} else {
			DrawRect(e.x + 9,  e.y + 8, 3, 3);
			DrawRect(e.x + 14, e.y + 8, 3, 3);
		}
	}
}
