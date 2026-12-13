#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "player.h"

// Survival makes enemies faster over time (1.0 = normal speed).
void EnemiesSetSpeedMul(float m);

// One step for every enemy. (lx, ly, lr) = lantern light centre and radius.
void EnemiesUpdate(const Player &p, float lx, float ly, float lr);
// Index of an enemy touching the player (frozen ones hurt too), or -1.
int EnemyTouchingPlayer(const Player &p);

#endif
