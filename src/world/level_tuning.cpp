#include "level_tuning.h"
#include "config.h"
#include "oil.h"
#include "enemy_ai.h"

// One entry per level (1..10). Change a number to make that level easier or harder.
//   DRAIN: how fast the lantern burns (1.0 = normal, 2.0 = twice as fast)
//   SPEED: how fast enemies move      (1.0 = normal)
static const float DRAIN[LEVEL_COUNT] = { 1.00f, 1.00f, 1.25f, 1.30f, 1.50f, 1.70f, 1.80f, 1.90f, 1.90f, 2.00f };
static const float SPEED[LEVEL_COUNT] = { 1.00f, 1.05f, 1.05f, 1.10f, 1.10f, 1.15f, 1.15f, 1.20f, 1.20f, 1.25f };

void LevelTuningApply(GameMode mode, int level) {
	bool inLevel = (mode == MODE_LEVELS && level >= 1 && level <= LEVEL_COUNT);
	OilSetDrainMul(inLevel ? DRAIN[level - 1] : 1.0f);
	EnemiesSetSpeedMul(inLevel ? SPEED[level - 1] : 1.0f);
}
