#include <stdlib.h>
#include "spawner.h"
#include "config.h"
#include "platform.h"
#include "objects.h"
#include "enemy.h"

static int oilTimer = 0, enemyTimer = 0;
static const float FLOOR_Y = 40.0f;                  // top of the arena floor
static const int   MAX_DROPS_ON_MAP = 6;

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
	int batChance = 25 + danger * 8;
	if (batChance > 65) batChance = 65;

	if (Rand(1, 100) <= batChance) {
		EnemyAdd(ENEMY_BAT, right ? Rand(500, 740) : Rand(20, 260), WORLD_H - 50);
	} else {
		int i = EnemyAdd(ENEMY_CRAWLER, right ? WORLD_W - 40 : 10, FLOOR_Y);
		if (i >= 0) gEnemies[i].dir = right ? -1 : 1;
	}
}

void SpawnerInit() {
	oilTimer = 200;
	enemyTimer = 480;                                // first enemy after ~8 seconds
	for (int i = 0; i < 4; i++) SpawnOil();
}

void SpawnerUpdate(const Player &pl, int danger) {
	if (--oilTimer <= 0) {
		SpawnOil();
		oilTimer = 200 + danger * 20;                // oil gets a bit scarcer
	}
	if (--enemyTimer <= 0) {
		int cap = 3 + danger;
		if (cap > MAX_ENEMIES - 2) cap = MAX_ENEMIES - 2;
		if (gEnemyCount < cap) SpawnEnemy(pl, danger);
		enemyTimer = 300 - danger * 35;              // enemies come faster
		if (enemyTimer < 80) enemyTimer = 80;
	}
}
