#ifndef LEVEL_DATA_H
#define LEVEL_DATA_H

#include "config.h"

const int LEVEL_ROWS = 14;
const int LEVEL_COLS = 24;

extern const char *const LEVELS_1_5[5][LEVEL_ROWS];
extern const char *const LEVELS_6_10[5][LEVEL_ROWS];
extern const char *const LEVEL_NAMES[LEVEL_COUNT];
extern const char *const ARENA_MAP[LEVEL_ROWS];       // survival room (map 0)
extern const char *const BOSS_MAP[LEVEL_ROWS];        // final boss chamber (map -1)

#endif
