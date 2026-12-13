#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "player.h"

// One step for every enemy. (lx, ly, lr) = lantern light centre and radius.
void EnemiesUpdate(const Player &p, float lx, float ly, float lr);
// True if a moving (not frozen) enemy touches the player.
bool EnemiesTouchPlayer(const Player &p);

#endif
