#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "player.h"

// Survival makes enemies faster over time (1.0 = normal speed).
void EnemiesSetSpeedMul(float m);

// One step for every enemy. (lx, ly, lr) = lantern light centre and radius.
void EnemiesUpdate(const Player &p, float lx, float ly, float lr);
// True if a moving (not frozen) enemy touches the player.
bool EnemiesTouchPlayer(const Player &p);

#endif
