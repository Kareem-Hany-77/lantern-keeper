#ifndef SPAWNER_H
#define SPAWNER_H

#include "player.h"

void SpawnerInit();                                  // resets timers, drops a few starting oil drops
void SpawnerUpdate(const Player &p, int danger);     // spawns oil + enemies over time (danger 0..9)

#endif
