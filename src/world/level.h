#ifndef LEVEL_H
#define LEVEL_H

// Builds level 1..10 (or 0 = survival arena) from its ASCII map (platforms, oil, enemies, door).
// Returns the player's start position in startX / startY.
bool LevelLoad(int level, float &startX, float &startY);

#endif
