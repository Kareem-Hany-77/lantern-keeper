#ifndef DOOR_H
#define DOOR_H

#include "player.h"

void DoorClear();
void DoorSet(float cellX, float cellY);   // bottom-left corner of the door's tile
void DoorDraw();                          // the door itself (before the darkness)
void DoorDrawGlow();                      // faint beacon so the exit can be spotted (after the darkness)
bool DoorTouched(const Player &p);

#endif
