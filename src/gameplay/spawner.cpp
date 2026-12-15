#include <stdlib.h>
#include "spawner.h"
#include "config.h"
#include "platform.h"
#include "objects.h"
#include "enemy.h"

static int oilTimer = 0, enemyTimer = 0;
static const float FLOOR_Y = 40.0f;                  // top of the arena floor
static const int   MAX_DROPS_ON_MAP = 8;

static int Rand(int a, int b) { return a + rand() % (b - a + 1); }

static void SpawnOil() {
	if (gPlatformCount == 0 || ObjectsOilCount() >= MAX_DROPS_ON_MAP) return;
	const Platform &p = gPlatforms[Rand(0, gPlatformCount - 1)];
	float x = p.x + 20 + Rand(0, (int)p.w - 40);
	ObjectAddOil(x, p.y + p.h + 20);
}

// Spawns on the side of the room that is far from the player
static void SpawnEnemy(const Player &pl, int danger) {
	bool right = pl.x < WORLD_W / 2;
	int maxGhosts = (danger >= 5) ? 2 : (danger >= 1) ? 1 : 0;       // first ghost after ~20 s, max 2
	if (EnemiesCount(ENEMY_GHOST) < maxGhosts && Rand(1, 100) <= 50) {
		float gx = right ? (float)Rand((int)WORLD_W - 260, (int)WORLD_W - 60) : (float)Rand(20, 220);
		EnemyAdd(ENEMY_GHOST, gx, (float)Rand(180, (int)WORLD_H - 180));
		return;
	}
	int batChance = 25 + danger * 8;
	if (batChance > 65) batChance = 65;

	if (Rand(1, 100) <= batChance) {
		float bx = right ? (float)Rand((int)WORLD_W - 320, (int)WORLD_W - 60) : (float)Rand(20, 280);
		EnemyAdd(ENEMY_BAT, bx, WORLD_H - 70);
	} else {
		int i = EnemyAdd(ENEMY_CRAWLER, right ? WORLD_W - 40 : 10, FLOOR_Y);
		if (i >= 0) gEnemies[i].dir = right ? -1 : 1;
	}
}

void SpawnerInit() {
	oilTimer = 200;
	enemyTimer = 480;                                // first enemy after ~8 seconds
	for (int i = 0; i < 5; i++) SpawnOil();
}

void SpawnerUpdate(const Player &pl, int danger) {
	if (--oilTimer <= 0) {
		SpawnOil();
		oilTimer = 200 + danger * 20;                // oil gets a bit scarcer
	}
	if (--enemyTimer <= 0) {
		int cap = 3 + danger / 2;                    // 3 at the start, 7 at the worst
		if (cap > MAX_ENEMIES - 2) cap = MAX_ENEMIES - 2;
		if (gEnemyCount < cap) SpawnEnemy(pl, danger);
		enemyTimer = 330 - danger * 20;              // enemies come a bit faster
		if (enemyTimer < 150) enemyTimer = 150;
	}
}
