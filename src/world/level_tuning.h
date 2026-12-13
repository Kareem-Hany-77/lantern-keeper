#ifndef LEVEL_TUNING_H
#define LEVEL_TUNING_H

#include "game.h"

// Sets how fast the lantern burns and how fast enemies move for this level.
// Survival starts at normal speed and ramps up by itself.
void LevelTuningApply(GameMode mode, int level);

#endif
