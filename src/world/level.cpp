#include "level.h"
#include "level_data.h"
#include "platform.h"
#include "objects.h"
#include "enemy.h"
#include "door.h"
#include "config.h"

static const float TILE = 40.0f;

static const char *const *MapOf(int level) {
	if (level < 0)  return BOSS_MAP;                   // final boss chamber
	if (level == 0) return ARENA_MAP;                  // survival arena
	if (level < 1 || level > LEVEL_COUNT) return 0;
	return (level <= 5) ? LEVELS_1_5[level - 1] : LEVELS_6_10[level - 6];
}

// Joins a run of the same tile character into one platform
static int AddRun(const char *row, int c, float y) {
	char ch = row[c];
	int e = c;
	while (e < LEVEL_COLS && row[e] == ch) e++;
	if (ch == '#') PlatformAdd(c * TILE, y,        (e - c) * TILE, TILE);
	else           PlatformAdd(c * TILE, y + 20.0f, (e - c) * TILE, 20.0f);   // thin ledge
	return e;
}

bool LevelLoad(int level, float &startX, float &startY) {
	const char *const *rows = MapOf(level);
	if (!rows) return false;

	PlatformsClear();  ObjectsClear();  EnemiesClear();  DoorClear();
	startX = 60;  startY = TILE;

	for (int r = 0; r < LEVEL_ROWS; r++) {
		float y = (LEVEL_ROWS - 1 - r) * TILE;            // bottom of this tile row
		int c = 0;
		while (c < LEVEL_COLS && rows[r][c]) {
			char ch = rows[r][c];
			float x = c * TILE;
			if (ch == '#' || ch == '=') { c = AddRun(rows[r], c, y); continue; }
			if (ch == 'P') { startX = x + (TILE - PLAYER_WIDTH) / 2;  startY = y; }
			if (ch == 'D') DoorSet(x, y);
			if (ch == 'o') ObjectAddOil(x + TILE / 2, y + TILE / 2);
			if (ch == 'c') EnemyAdd(ENEMY_CRAWLER, x + 5, y);
			if (ch == 'b') EnemyAdd(ENEMY_BAT, x + 7, y + 12);
			if (ch == 'g') EnemyAdd(ENEMY_GHOST, x + 7, y + 5);
			c++;
		}
	}
	return true;
}
