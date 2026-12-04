#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "player.h"

// One physics step: input -> gravity -> move -> collide with gPlatforms
void MovePlayer(Player &p);

#endif
