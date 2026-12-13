#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "enemy.h"
#include "shapes.h"

Enemy gEnemies[MAX_ENEMIES];
int   gEnemyCount = 0;

void EnemiesClear() { gEnemyCount = 0; }

int EnemyAdd(EnemyType type, float x, float y) {
	if (gEnemyCount >= MAX_ENEMIES) return -1;
	Enemy &e = gEnemies[gEnemyCount++];
	e.type = type;
	e.x = x;  e.y = y;
	e.w = (type == ENEMY_CRAWLER) ? 30.0f : 26.0f;
	e.h = (type == ENEMY_CRAWLER) ? 22.0f : 16.0f;
	e.vy = 0;  e.dir = -1;
	e.onGround = false;  e.frozen = false;  e.frozenFrames = 0;
	e.phase = gEnemyCount * 1.7f;
	return gEnemyCount - 1;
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

void EnemiesLoadTest() {
	EnemiesClear();
	EnemyAdd(ENEMY_CRAWLER, 520, 60);     // floor
	EnemyAdd(ENEMY_CRAWLER, 430, 240);    // middle platform
	EnemyAdd(ENEMY_BAT,     650, 420);
	EnemyAdd(ENEMY_BAT,     250, 480);
}

static void SetBodyColor(const Enemy &e) {
	if (e.frozen) glColor3f(0.33f, 0.36f, 0.50f);     // stone-grey when frozen
	else          glColor3f(0.09f, 0.03f, 0.14f);     // almost black when moving
}

static void DrawCrawler(const Enemy &e) {
	SetBodyColor(e);
	DrawRect(e.x, e.y, e.w, 14);
	glBegin(GL_TRIANGLES);                            // spikes on the back
	for (int i = 0; i < 3; i++) {
		float sx = e.x + 2 + i * 10;
		glVertex2f(sx, e.y + 14);  glVertex2f(sx + 8, e.y + 14);  glVertex2f(sx + 4, e.y + e.h);
	}
	glEnd();
}

static void DrawBat(const Enemy &e) {
	SetBodyColor(e);
	DrawRect(e.x + 8, e.y + 2, 10, 12);
	float flap = e.frozen ? 0.0f : sinf(e.phase * 3.0f) * 6.0f;
	glBegin(GL_TRIANGLES);                            // wings
		glVertex2f(e.x + 8,  e.y + 4);  glVertex2f(e.x + 8,  e.y + 12);  glVertex2f(e.x - 4,        e.y + 8 + flap);
		glVertex2f(e.x + 18, e.y + 4);  glVertex2f(e.x + 18, e.y + 12);  glVertex2f(e.x + e.w + 4,  e.y + 8 + flap);
	glEnd();
}

void EnemiesDraw() {
	for (int i = 0; i < gEnemyCount; i++) {
		if (gEnemies[i].type == ENEMY_CRAWLER) DrawCrawler(gEnemies[i]);
		else                                   DrawBat(gEnemies[i]);
	}
}

void EnemiesDrawEyes() {
	glColor3f(1.0f, 0.80f, 0.15f);
	for (int i = 0; i < gEnemyCount; i++) {
		const Enemy &e = gEnemies[i];
		if (e.frozen) continue;                       // frozen enemies close their eyes
		if (e.type == ENEMY_CRAWLER) {
			float ex = (e.dir > 0) ? e.x + 16 : e.x + 2;
			DrawRect(ex, e.y + 8, 4, 4);
			DrawRect(ex + 6, e.y + 8, 4, 4);
		} else {
			DrawRect(e.x + 9,  e.y + 8, 3, 3);
			DrawRect(e.x + 14, e.y + 8, 3, 3);
		}
	}
}
